#include <Servo.h>

// Ultrasonic sensor pins
const int trigPin = 11;
const int echoPin = 12;

// Distance measurement
long duration;
int distance;

// Gun firing state
bool hasShot = false;

// Servo objects
Servo radarServo;   // Rotates the ultrasonic sensor (Radar)
Servo gunServo;     // Aims the rocket launcher
Servo fireServo;    // Fires the rocket

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);

  // Attach servos to pins
  radarServo.attach(9);
  gunServo.attach(5);
  fireServo.attach(6);

  // Initial positions
  radarServo.write(20);
  fireServo.write(100);   // Load position
  gunServo.write(90);     // Aim center
   delay(1000);

}

void loop() {
  // Scan from 20 to 160 degrees
  for (int i = 20; i <= 160; i++) {
    radarServo.write(i);
    delay(20);

    distance = calculateDistance();

    if (!hasShot && distance > 0 && distance < 30) {
      shoot(i, distance);
      
    }
    
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }

  // Scan back from 1600 to 20 degrees
  for (int i = 160; i >= 20; i--) {
    radarServo.write(i);
    delay(20);

    distance = calculateDistance();

    if (!hasShot && distance > 0 && distance < 30) {
      shoot(i-50, distance);
     
    }

    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
}

// Calculates distance using ultrasonic sensor
int calculateDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  return distance;
}

// Aims the gun smoothly and fires
void shoot(int radarAngleDeg, int targetDistance) {
  float theta0 = radians(radarAngleDeg);

  // Relative position between sensor and launcher
  float deltaY = 8; // Sensor is 8 cm above launcher
  float deltaX = 0;  // Same horizontal line

  // Compute target position
  float targetX = targetDistance * cos(theta0) - deltaX;
  float targetY = targetDistance * sin(theta0) - deltaY;

  // Compute angle for launcher
  float theta1 = atan2(targetY, targetX);
  int launcherAngleDeg = degrees(theta1);

  // Smoothly aim the gun
  smoothAimTo(launcherAngleDeg);

  // Fire!
 
  hasShot = true;

  fireServo.write(70);   // Fire position
  delay(500);
  fireServo.write(100);  // Reload position
}

// Rotates the gun to the target angle smoothly
void smoothAimTo(int targetAngle) {
  int currentAngle = gunServo.read();

  if (currentAngle < targetAngle) {
    
    for (int i = currentAngle; i <= targetAngle +30 ; i++) {
      gunServo.write(i);
      delay(5);  // Adjust for speed/smoothness
    }
  } else {
   
    for (int i = currentAngle; i >= targetAngle + 30 ;i--) {
      gunServo.write(i);
      delay(5);
    }
  }
}
