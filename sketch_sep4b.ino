// Declare PWM variables as registers for faster access
int leftPWM = 0;
int rightPWM = 0;

int lastD = 0; // last decision

// Pin assignments
const int l = 2, c = 3, r = 4;  // left, center, right
const int ena = 11, in1 = 10, in2 = 9;  // left motor
const int in3 = 8, in4 = 7, enb = 6;  // right motor

// Speed settings
const int MAX = 250;
const int BASE_SPEED = MAX;  
const int SLOW_SPEED = MAX * 0.5;
const int AVERAGE_SPEED = MAX * 0.8;
float DIFF = 0.98; // Speed difference factor

void setup() {
  // Initialize motor and sensor pins
  int inputPins[] = {l, c, r};
  int outputPins[] = {ena, in1, in2, in3, in4, enb};

  // Set sensor pins as inputs
  for (int i = 0; i < 3; i++) pinMode(inputPins[i], INPUT);
  // Set motor pins as outputs
  for (int i = 0; i < 6; i++) pinMode(outputPins[i], OUTPUT);
}

void loop() {
  // Read sensor states (using registers for faster access)
  bool L = digitalRead(l);
  bool C = digitalRead(c);
  bool R = digitalRead(r);

  // Fast sensor decision making using boolean logic
  bool IN1 = (!L && (R || C));  // Turning right
  bool IN2 = (L && !C && !R);   // Hard left
  bool IN3 = (!R && (L || C));  // Turning left
  bool IN4 = (!L && !C && R);   // Turning right (alternative condition)

  // Decision-making process for movement direction
  if (IN1 && !IN3) lastD = 1;  // Turning right
  else if (IN1 && IN3) lastD = 0;  // Forward
  else if (!IN1 && IN3) lastD = 2;  // Turning left

  // Handle lost line by using last known direction
  if (!(IN1 || IN2 || IN3 || IN4)) {
    switch (lastD) {
      case 0: IN1 = 1; IN3 = 1; break;  // Forward
      case 1: IN1 = 1; IN4 = 1; break;  // Bias right
      case 2: IN2 = 1; IN3 = 1; break;  // Bias left
    }
  }

  // Adjust PWM for motor speeds based on sensor readings
  if (!L && C && !R) {  // Centered (010)
    leftPWM = BASE_SPEED;
    rightPWM = BASE_SPEED * DIFF;
  }
  else if (!L && !C && R) {  // Right (001/011)
    leftPWM = AVERAGE_SPEED;
    rightPWM = SLOW_SPEED * DIFF;
  }
  else if (!L && R && C) {
    leftPWM = AVERAGE_SPEED;
    rightPWM = SLOW_SPEED * 0.8 * DIFF;
  }
  else if (L && !C && !R) {  // Left (100/110)
    leftPWM = SLOW_SPEED;
    rightPWM = AVERAGE_SPEED * DIFF;
  }
  else if (L && C && !R) {
    leftPWM = SLOW_SPEED * 0.8 * DIFF;
    rightPWM = BASE_SPEED * DIFF;    
  }
  else if ((!L && !C && !R) || (L && !C && R)) {  // Line lost (000/101)
    switch (lastD) {
      case 0: leftPWM = AVERAGE_SPEED; rightPWM = AVERAGE_SPEED * DIFF; break; // Forward
      case 1: leftPWM = AVERAGE_SPEED; rightPWM = SLOW_SPEED * DIFF; break; // Bias right
      case 2: leftPWM = SLOW_SPEED; rightPWM = AVERAGE_SPEED * DIFF; break; // Bias left
    }
  }
  
  // Apply PWM to motors using analogWrite for speed control
  analogWrite(ena, leftPWM);
  analogWrite(enb, rightPWM);

  // Set motor directions based on PWM values
  digitalWrite(in1, IN1);
  digitalWrite(in2, IN2);
  digitalWrite(in3, IN3);
  digitalWrite(in4, IN4);
}
