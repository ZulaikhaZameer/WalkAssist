#include <SoftwareSerial.h>

// HC-05: RX=10, TX=11
SoftwareSerial BT(10, 11);

// ── Pin definitions ──────────────────────────────────────────────────────────
const int TRIG_L = 2, ECHO_L = 3;
const int TRIG_R = 4, ECHO_R = 5;
const int TRIG_D = 6, ECHO_D = 7;

// ── Zone thresholds (cm) ─────────────────────────────────────────────────────
const int ZONE_CRITICAL = 50;
const int ZONE_NEAR     = 120;
const int ZONE_FAR      = 250;

// ── Filter config ─────────────────────────────────────────────────────────────
const int MEDIAN_SAMPLES = 5;   // must be odd
const int SENSOR_DELAY   = 15;  // ms between individual pings
const int CYCLE_DELAY    = 40;  // ms between full cycles

// ── Single ping ───────────────────────────────────────────────────────────────
long pingCm(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(4);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 38000);
  if (duration == 0) return -1;
  return duration * 0.034 / 2;
}

// ── Insertion sort (small array, fast enough) ─────────────────────────────────
void sortArray(long arr[], int n) {
  for (int i = 1; i < n; i++) {
    long key = arr[i];
    int j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j--;
    }
    arr[j + 1] = key;
  }
}

// ── Median filter: take N samples, return middle value ────────────────────────
// Out-of-range readings (-1) are replaced with 400 so they sort to the top
// and the median naturally ignores them when < half the samples are bad
long medianRead(int trigPin, int echoPin) {
  long samples[MEDIAN_SAMPLES];
  for (int i = 0; i < MEDIAN_SAMPLES; i++) {
    long d = pingCm(trigPin, echoPin);
    samples[i] = (d < 0) ? 400 : d;  // treat out-of-range as 400cm (CLEAR)
    delay(SENSOR_DELAY);
  }
  sortArray(samples, MEDIAN_SAMPLES);
  long median = samples[MEDIAN_SAMPLES / 2];
  // If majority were out-of-range, return -1
  return (median >= 400) ? -1 : median;
}

// ── Zone classifier ───────────────────────────────────────────────────────────
String getZone(long cm) {
  if (cm < 0)             return "OUT_OF_RANGE";
  if (cm < ZONE_CRITICAL) return "CRITICAL";
  if (cm < ZONE_NEAR)     return "NEAR";
  if (cm < ZONE_FAR)      return "FAR";
  return "CLEAR";
}

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  pinMode(TRIG_L, OUTPUT); pinMode(ECHO_L, INPUT);
  pinMode(TRIG_R, OUTPUT); pinMode(ECHO_R, INPUT);
  pinMode(TRIG_D, OUTPUT); pinMode(ECHO_D, INPUT);

  Serial.println("WalkAssist — Median Filter Active");
}

void loop() {
  long distL = medianRead(TRIG_L, ECHO_L);
  long distR = medianRead(TRIG_R, ECHO_R);
  long distD = medianRead(TRIG_D, ECHO_D);

  String zoneL = getZone(distL);
  String zoneR = getZone(distR);
  String zoneD = getZone(distD);

  String msg = "L:" + String(distL) + "," + zoneL +
               "|R:" + String(distR) + "," + zoneR +
               "|D:" + String(distD) + "," + zoneD;

  BT.println(msg);
  Serial.println(msg);

  delay(CYCLE_DELAY);
}