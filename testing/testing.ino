
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// PCA9685 settings
#define SERVOMIN 120
#define SERVOMAX 550
#define SERVO_FREQ 50
<<<<<<< HEAD

#define NUM_SERVOS 8
=======
#define NUM_SERVOS 8

// ==========================================
// SERVO MOVEMENT SETTINGS
// ==========================================

int SERVO_STEP_DELAY = 20;
int WALK_DELAY = 100;

// Current servo angles
int currentAngle[NUM_SERVOS] = {
  90, 90, 90, 90,
  90, 90, 90, 90
};

// ==========================================
// WALKING ANGLES
// ==========================================

// Even channels = HIP
// Odd channels = KNEE
int HIP_FORWARD = 75;
int HIP_BACKWARD = 110;
int KNEE_UP = 75;
int KNEE_DOWN = 80;


// ==========================================
// SERVO CONTROL
// ==========================================
>>>>>>> 43c5ba3ad89df85d10554328845ecc843e968003

// Global smooth movement settings
#define MOVE_STEPS 70

int SERVO_MOVE_DELAY = 50;  // Global speed control (ms)

#define WALK_DELAY 200

// Servo channels
#define FL_HIP 0
#define FL_KNEE 1
#define FR_HIP 2
#define FR_KNEE 3
#define BL_HIP 4
#define BL_KNEE 5
#define BR_HIP 6
#define BR_KNEE 7

// Current servo angles
int currentAngle[8] = {
  90, 90, 90, 90,
  90, 90, 90, 90
};

// =================================
// ANGLE TO PULSE
// =================================
int angleToPulse(int angle) {

<<<<<<< HEAD
  angle = constrain(angle, 0, 180);

=======
>>>>>>> 43c5ba3ad89df85d10554328845ecc843e968003
  return map(angle, 0, 180, SERVOMIN, SERVOMAX);

}

<<<<<<< HEAD
// =================================
// SYNCHRONIZED SMOOTH MOVEMENT
// =================================
void moveAll(int target[]) {

  int start[8];
  int maxDistance = 0;

  for (int i = 0; i < NUM_SERVOS; i++) {

    target[i] = constrain(target[i], 0, 180);

    start[i] = currentAngle[i];

    int distance = abs(target[i] - start[i]);

    if (distance > maxDistance) {
      maxDistance = distance;
    }
  }

  if (maxDistance == 0) return;

  for (int step = 1; step <= MOVE_STEPS; step++) {

    float t = (float)step / MOVE_STEPS;

    // Smooth acceleration and deceleration
    float smooth = t * t * (3.0 - 2.0 * t);

    for (int i = 0; i < NUM_SERVOS; i++) {

      int angle = round(
        start[i] + (target[i] - start[i]) * smooth);

      pwm.setPWM(i, 0, angleToPulse(angle));

      currentAngle[i] = angle;
    }

    delay(SERVO_MOVE_DELAY);
  }

  for (int i = 0; i < NUM_SERVOS; i++) {

    currentAngle[i] = target[i];

    pwm.setPWM(i, 0, angleToPulse(target[i]));
=======

void servoWrite(int channel, int angle) {

  angle = constrain(angle, 0, 180);

  pwm.setPWM(channel, 0, angleToPulse(angle));

  currentAngle[channel] = angle;

}


// ==========================================
// SMOOTH MOVEMENT OF ALL 8 SERVOS
// ==========================================

void moveAll(
  int target0, int target1,
  int target2, int target3,
  int target4, int target5,
  int target6, int target7
) {

  int targets[NUM_SERVOS] = {
    target0, target1,
    target2, target3,
    target4, target5,
    target6, target7
  };

  bool moving = true;

  while (moving) {

    moving = false;

    for (int i = 0; i < NUM_SERVOS; i++) {

      if (currentAngle[i] < targets[i]) {

        currentAngle[i]++;
        servoWrite(i, currentAngle[i]);
        moving = true;

      }

      else if (currentAngle[i] > targets[i]) {

        currentAngle[i]--;
        servoWrite(i, currentAngle[i]);
        moving = true;

      }

    }

    delay(SERVO_STEP_DELAY);

>>>>>>> 43c5ba3ad89df85d10554328845ecc843e968003
  }

}

<<<<<<< HEAD
// =================================
// STANDING POSITION
// =================================
void Stand() {

  int target[8] = {
    90, 90,  // Front Left
    90, 90,  // Front Right
    80, 90,  // Back Left
    90, 90   // Back Right
  };

  moveAll(target);
}

// =================================
// WALK PHASE 1
// FL + BR
// =================================
void WalkPhase1() {

  int target[8] = {
    100, 100,  // Front Right
    100, 100,  // Front Left
    80, 80,    // Back Right
    80, 70     // Back Left

  };

  moveAll(target);

  delay(WALK_DELAY);
}

// =================================
// WALK PHASE 2
// FR + BL
// =================================
void WalkPhase2() {

  int target[8] = {

    80, 80,  // Front Right
    80, 80,  // Front Left

    100, 100,  // Back Right
    100, 90    // Back Left
  };

  moveAll(target);

  delay(WALK_DELAY);
}

// =================================
// CONTINUOUS DOG WALKING
// =================================
void Walk() {
  WalkPhase2();
  WalkPhase1();
}

// =================================
// SIT POSITION
// =================================
void Sit() {

  int target[8] = {
    130, 20,
    50, 150,
    130, 20,
    50, 150
  };

  moveAll(target);
}

// =================================
// SETUP
// =================================
void setup() {

  Serial.begin(115200);

=======

// ==========================================
// INITIAL POSITION
// ==========================================

void set() {

  moveAll(
    90, 90,
    90, 90,
    90, 90,
    90, 90
  );

}


// ==========================================
// SIT POSTURE (ORIGINAL ANGLES UNCHANGED)
// ==========================================

void sit() {

  moveAll(
    130, 20,
    50, 150,
    130, 20,
    50, 150
  );

}


// ==========================================
// STAND POSTURE (ORIGINAL ANGLES UNCHANGED)
// ==========================================

void stand() {

  moveAll(
    90, 90,
    90, 90,
    90, 90,
    90, 90
  );

}


// ==========================================
// DOG WALKING GAIT
// ==========================================

// CHANNEL MAPPING:
//
// 0 = Front Left HIP
// 1 = Front Left KNEE
//
// 2 = Front Right HIP
// 3 = Front Right KNEE
//
// 4 = Rear Left HIP
// 5 = Rear Left KNEE
//
// 6 = Rear Right HIP
// 7 = Rear Right KNEE
void walkPhase1() {

  moveAll(
    HIP_FORWARD, KNEE_UP,       // Front Left
    HIP_BACKWARD, KNEE_DOWN,    // Front Right
    HIP_BACKWARD, KNEE_DOWN,    // Rear Left
    HIP_FORWARD, KNEE_UP        // Rear Right
  );

  delay(100);
}


// PHASE 2
// Front Left + Rear Right come down

void walkPhase2() {

  moveAll(
    HIP_BACKWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_DOWN
  );

  delay(100);
}


// PHASE 3
// Front Right + Rear Left lift together

void walkPhase3() {

  moveAll(
    HIP_BACKWARD, KNEE_DOWN,
    HIP_FORWARD, KNEE_UP,
    HIP_FORWARD, KNEE_UP,
    HIP_BACKWARD, KNEE_DOWN
  );

  delay(100);
}


// PHASE 4
// Front Right + Rear Left come down

void walkPhase4() {

  moveAll(
    HIP_BACKWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_DOWN
  );

  delay(100);
}


// COMPLETE WALKING CYCLE

void walk() {

  walkPhase1();
  walkPhase2();

  walkPhase3();
  walkPhase4();

}
// ==========================================
// COMPLETE WALKING CYCLE
// ==========================================

void walk() {

  walkPhase1();

  walkPhase2();

  walkPhase3();

  walkPhase4();

}


// ==========================================
// SETUP
// ==========================================

void setup() {

>>>>>>> 43c5ba3ad89df85d10554328845ecc843e968003
  Wire.begin();

  pwm.begin();

  pwm.setOscillatorFrequency(27000000);

  pwm.setPWMFreq(SERVO_FREQ);

<<<<<<< HEAD
  delay(500);

  Stand();

  Serial.println("DOG ROBOT READY");
  Serial.println("W = WALK");
  Serial.println("S = SIT");
  Serial.println("T = STAND");
}

// =================================
// LOOP
// =================================
void loop() {
  /*
  if (Serial.available()) {
    char command = Serial.read();
    switch (command) {
      case 'W':
      case 'w':
        Serial.println("DOG WALKING");
        Walk();
        break;
      case 'S':
      case 's':
        Serial.println("DOG SITTING");
        Sit();
        break;
      case 'T':
      case 't':
        Serial.println("DOG STANDING");
        Stand();
        break;
    }
  }
  */

  for (int i = 0; i <= 10; i++) {
    Walk();
  }

  delay(3000);
  Sit();
  delay(3000);
  Stand();
  delay(3000);
  Sit();
  delay(3000);
  Stand();
  delay(3000);
=======
  // Initialize all servos at 90 degrees

  for (int i = 0; i < NUM_SERVOS; i++) {

    servoWrite(i, 90);

  }

  delay(1000);

  stand();

}


// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  walk();

>>>>>>> 43c5ba3ad89df85d10554328845ecc843e968003
}
