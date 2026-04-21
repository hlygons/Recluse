/*
 * TinyFilmFestival V2 - Distance Threshold
 * 02_Animation_Mode/Distance_Threshold
 * 
 * Switch between animations based on distance zones (thresholds).
 * The animation is always playing — distance determines which one.
 * 
 * Hardware:
 * - Arduino UNO R4 WiFi (built-in 12×8 LED Matrix)
 * - HC-SR04 ultrasonic sensor (Trigger: A0, Echo: A1)
 * 
 * Library: EasyUltrasonic by George Spulber
 * 
 * Concept: THRESHOLDS
 * Thresholds divide sensor input into discrete zones.
 * Each zone triggers a different mode/state.
 * 
 * LED Matrix Layout (12 columns x 8 rows):
 * 
 *      x=0  x=1  x=2  x=3  x=4  x=5  x=6  x=7  x=8  x=9  x=10 x=11
 *     +----+----+----+----+----+----+----+----+----+----+----+----+
 * y=0 |  0 |  1 |  2 |  3 |  4 |  5 |  6 |  7 |  8 |  9 | 10 | 11 |
 *     +----+----+----+----+----+----+----+----+----+----+----+----+
 * y=1 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 | 21 | 22 | 23 |
 *     +----+----+----+----+----+----+----+----+----+----+----+----+
 * y=2 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 31 | 32 | 33 | 34 | 35 |
 *     +----+----+----+----+----+----+----+----+----+----+----+----+
 * y=3 | 36 | 37 | 38 | 39 | 40 | 41 | 42 | 43 | 44 | 45 | 46 | 47 |
 *     +----+----+----+----+----+----+----+----+----+----+----+----+
 * y=4 | 48 | 49 | 50 | 51 | 52 | 53 | 54 | 55 | 56 | 57 | 58 | 59 |
 *     +----+----+----+----+----+----+----+----+----+----+----+----+
 * y=5 | 60 | 61 | 62 | 63 | 64 | 65 | 66 | 67 | 68 | 69 | 70 | 71 |
 *     +----+----+----+----+----+----+----+----+----+----+----+----+
 * y=6 | 72 | 73 | 74 | 75 | 76 | 77 | 78 | 79 | 80 | 81 | 82 | 83 |
 *     +----+----+----+----+----+----+----+----+----+----+----+----+
 * y=7 | 84 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 93 | 94 | 95 |
 *     +----+----+----+----+----+----+----+----+----+----+----+----+
 */



 #include "TinyFilmFestival.h"
#include <EasyUltrasonic.h>
#include "FINAL.h"
#include "BACKWARDS2.h"

TinyScreen screen;
// Distance sensor
int trigPin = A0;
int echoPin = A1;
EasyUltrasonic ultrasonic;
const int FAR_THRESHOLD = 20;  // Beyond this = idle

int previous_dist = 999;
int dist;
int speed = 200;
volatile boolean final_played = false;
volatile boolean backwards_played = false;
int distance_change_threshold = 20;

void playFINAL() {
  screen.setSpeed(speed);
  screen.play(FINAL, ONCE);
  while (screen.getCurrentFrame() < screen.getTotalFrames()) {
    screen.update();
  }
   final_played = true;
}

void playBACKWARDS() {
  screen.setSpeed(speed);
  screen.play(BACKWARDS, ONCE);
  while (screen.getCurrentFrame() < screen.getTotalFrames()) {
    screen.update();
  }
  backwards_played = true;
}

void setup() {
  Serial.begin(9600);
  delay(2000);
  // add max and min distances to echo
  ultrasonic.attach(trigPin, echoPin, 2,   200);
  screen.begin();
}
void loop() {
  delay(500);
  dist = ultrasonic.getDistanceCM();
  Serial.print(" Dist =");
  Serial.print(dist);
  Serial.print(" previous_dist =");
  Serial.print(previous_dist);
  Serial.print(" abs(previous_dist - dist)=");
  Serial.println(abs(previous_dist - dist));

  if (abs(previous_dist - dist) > distance_change_threshold) {

    // over the change threshold

    if (dist > FAR_THRESHOLD && !final_played) {
      Serial.println(" Distance is greater than FAR_THRESHOLD"); 
      backwards_played = false;
      playFINAL();
    } 
    if (dist <= FAR_THRESHOLD && !backwards_played) {
      Serial.println(" Distance is Less than or equal to FAR_THRESHOLD"); 
      final_played = false;
      playBACKWARDS();
    }
    previous_dist = dist;
  }
}

