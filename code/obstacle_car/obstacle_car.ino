#include <Servo.h>
#include <Ultrasonic.h>
#include <SoftwareSerial.h>

// Main pin configurations
const uint8_t servoPin = 5;

const uint8_t motorApin1 = 13;
const uint8_t motorApin2 = 12;
const uint8_t enaPin = 11;

const uint8_t motorBpin1 = 8;
const uint8_t motorBpin2 = 7;
const uint8_t enbPin = 6;

const uint8_t rxPin = 2;
const uint8_t txPin = 3;

const uint8_t triggerPin = 9;
const uint8_t echoPin = 10;

// Serial monitor configurations
const long usbSerialMonitorBaud = 9600;
const long softwareSerialMonitorBaud = 9600;

// DC motor configurations
const uint8_t motorAspeed = 200;
const uint8_t motorBspeed = 200;
const long motorForwardDurationInMillis = 500;
const long motorBackwardDurationInMillis = 200;
const long motorRightDurationInMillis = 100;
const long motorLeftDurationInMillis = 100;

const char MOTOR_FORWARD = '1'; 
const char MOTOR_BACKWARD = '3'; 
const char MOTOR_LEFT = '4'; 
const char MOTOR_RIGHT = '2';

// Servo motor configurations
const long servoRorateDurationInMillis = 15;
const int SERVO_DEFAULT_POSITION = 90;
const int SERVO_RIGHT_POSITION = 50;
const int SERVO_LEFT_POSITION = 130;

// Ultrasonic sensor configurations
const int safeRangeInCm = 15;

Servo servo;
Ultrasonic ultrasonic = Ultrasonic(triggerPin, echoPin);
SoftwareSerial btSerial(rxPin, txPin);

int currentAngle = SERVO_DEFAULT_POSITION;

void setup() {
  
  // Servo motor configuration
  servo.attach(servoPin);
  // Reset servo motor to default poistion
  servo.write(currentAngle);

  // Motor A configuration(at left side)
  pinMode(motorApin1, OUTPUT);
  pinMode(motorApin2, OUTPUT);
  analogWrite(enaPin, motorAspeed);

  // Motor B configuration(at right side)
  pinMode(motorBpin1, OUTPUT);
  pinMode(motorBpin2, OUTPUT);
  analogWrite(enbPin, motorBspeed);

  // Initialize serial monitors
  Serial.begin(usbSerialMonitorBaud);
  btSerial.begin(softwareSerialMonitorBaud);
  Serial.println("Bluetooth is ready");

}

void loop() {

  // check if any bluetooth communication is coming
  if (btSerial.available() > 0) {
    // communication received and read the message
    char receivedMessage = btSerial.read();
    
    switch (receivedMessage) {
      case MOTOR_FORWARD:
        // forward movement with obstacle check
        if (!isObstacleFound()) {
          turnMotorForward();
        }
        break;
      
      case MOTOR_BACKWARD:
        // backward movement
        turnMotorBackward();
        break;

      case MOTOR_RIGHT:
        // right side movement with obstacle check
        rotateServo(SERVO_RIGHT_POSITION);

        if (!isObstacleFound()) {
          turnMotorRight();
        }

        rotateServo(SERVO_DEFAULT_POSITION);
        break;
      
      case MOTOR_LEFT:
        // left side movement with obstacle check
        rotateServo(SERVO_LEFT_POSITION);

        if (!isObstacleFound()) {
          turnMotorLeft();
        }

        rotateServo(SERVO_DEFAULT_POSITION);
        break;

      default:
       // unknown message
       Serial.println("Message is not defined");
       break;
    }

  }

}

void turnMotorForward() {

  digitalWrite(motorApin1, LOW);
  digitalWrite(motorApin2, HIGH);

  digitalWrite(motorBpin1, HIGH);
  digitalWrite(motorBpin2, LOW);

  delay(motorForwardDurationInMillis);
  stopMotor();

}

void turnMotorBackward() {

  digitalWrite(motorApin1, HIGH);
  digitalWrite(motorApin2, LOW);

  digitalWrite(motorBpin1, LOW);
  digitalWrite(motorBpin2, HIGH);

  delay(motorBackwardDurationInMillis);
  stopMotor();

}

void turnMotorRight() {

  digitalWrite(motorApin1, LOW);
  digitalWrite(motorApin2, HIGH);

  digitalWrite(motorBpin1, LOW);
  digitalWrite(motorBpin2, HIGH);

  delay(motorRightDurationInMillis);
  stopMotor();

}

void turnMotorLeft() {

  digitalWrite(motorApin1, HIGH);
  digitalWrite(motorApin2, LOW);

  digitalWrite(motorBpin1, HIGH);
  digitalWrite(motorBpin2, LOW);

  delay(motorLeftDurationInMillis);
  stopMotor();

}

void stopMotor() {

  digitalWrite(motorApin1, LOW);
  digitalWrite(motorApin2, LOW);

  digitalWrite(motorBpin1, LOW);
  digitalWrite(motorBpin2, LOW);

}

bool isObstacleFound() {

  int distance = ultrasonic.read();
  return distance < safeRangeInCm;

}

// Servo rotating mechanism with precize positioning
void rotateServo(int targetAngle) {

  if (targetAngle < 0 || targetAngle > 180) {
    return;
  }

  while (currentAngle < targetAngle) {
    currentAngle++;
    servo.write(currentAngle);
    delay(servoRotateDurationInMillis);
  }

  while (currentAngle > targetAngle) {
    currentAngle--;
    servo.write(currentAngle);
    delay(servoRotateDurationInMillis);
  }

}
