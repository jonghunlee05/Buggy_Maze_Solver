#include <Servo.h>
Servo servo;

// Adjustments

// Moved 3.3V to 5V
// Ultrasonic Sensor VCC to the 5V column
// Servo from pin 2 to 3
// Shift in1 - in4 from pin 3 - 6 to pin 4 - 7
// Removed the ENA and ENB wires (pin 10 and 9)

int enb = 9;
int in4 = 7;
int in3 = 6;
int in2 = 5;
int in1 = 4;
int ena = 10;
int echo = 11;
int trig = 12;

long duration, distance;

// Moving Functions
void moveForward() {

 analogWrite(in1, 130);
 digitalWrite(in2, LOW);
 analogWrite(in3, 255);
 digitalWrite(in4, LOW);
}

void stopMotors(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4,LOW);
}

void turnLeft() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void turnRight() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void moveBackward() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  
}

int getDistance() {

  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  duration = pulseIn(echo, HIGH);
  distance = (duration/2) * 0.0343;

  return distance;
}

// Setup
void setup() {
  // put your setup code here, to run once:
  servo.attach(3); // attach servo to pin 3 squiggly

  pinMode(enb, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(ena, OUTPUT);

  pinMode(echo, INPUT);
  pinMode(trig, OUTPUT);

  analogWrite(ena, 250);
  analogWrite(enb, 250);

  Serial.begin(9600);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  // Sets it to the original position
  servo.write(180);

}

// Main Code
void loop() {

  servo.write(90);
  delay(500);

  // Measure forward distance
  long forwardDistance = getDistance();
  Serial.print("Forward Distance: ");
  Serial.println(forwardDistance);

  if(forwardDistance < 20) {
    stopMotors();
    delay(500);
    
    servo.write(0); // Look left
    delay(500);
    
    // Measures the left Distance
    long leftDistance = getDistance();
    Serial.print("Left Distance: ");
    Serial.println(leftDistance);

    servo.write(180); // Look right
    delay(500);

    // Measures the right Distance
    long rightDistance = getDistance();
    Serial.print("Right Distance: ");
    Serial.println(rightDistance);

    // Return servo to the center
    servo.write(90); // Return servo to center
    delay(500);

    // Decide movement
    if(leftDistance > 20 && rightDistance > 20) {
      turnRight();
      delay(400);
      stopMotors();

      Serial.println("MOVE LEFT");
      delay(600);

    } else if (rightDistance > 20) {
      turnRight();
      delay(600); // If you want it more right, then higher. If you want it less right, then lesser.
      stopMotors();

      Serial.println("MOVE RIGHT");
      delay(500);

    } else if (leftDistance > 20) {
      turnLeft();
      delay(400); // If you want it more left, then higher. If you want it less left, then lesser.
      stopMotors();

      Serial.println("MOVE LEFT");
      delay(500);

    }
    
    else {

      // turn right but 180
      turnRight();
      delay(800);

      stopMotors();
      Serial.println("MOVE BACK");

      delay(500);
    }

    stopMotors();
    

  }else {
    // Move forward if no obstacle
    moveForward();
    Serial.println("MOVE FORWARD");

  }

  delay(100);
  

}
