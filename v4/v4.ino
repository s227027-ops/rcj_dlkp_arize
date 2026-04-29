#include <PeanutKingSoccerV4.h>
static PeanutKingSoccerV4 robot = PeanutKingSoccerV4();

// Keep these as your global variables
int baseSpeed = 120; 
int targetHeading = 90;
float ballAngle;
float distance;


void setup() {
  robot.init();
  Serial3.begin(115200);
  Serial.begin(115200);
  robot.init();
  robot.tft.setTextSize(1);
  robot.tft.setTextColor(ST7735_WHITE);
  robot.tft.setCursor(0, 0);
  robot.tft.print("Hello World.");

}

// Your helper function to talk to motor ports
void robotAllmotors(int speed1, int speed2, int speed3, int speed4) {
  robot.motorSet(0, speed1);
  robot.motorSet(1, speed2);
  robot.motorSet(2, speed3);
  robot.motorSet(3, speed4);
}

// The math function using your specific logic
void calculateDrive(int speed, float angle, int compass , float Xratio) {
    // 1. Calculate Rotation Correction (W)
    float error = targetHeading - compass;
    if (error > 180) error -= 360;
    if (error < -180) error += 360;
    float W = error * 1.25;

    // 2. Vector Decomposition
    float rad = angle * PI / 180.0;
    float Vx = speed * cos(rad)* Xratio; 
    float Vy = speed * sin(rad); 

    // 3. Motor Mixing
    float m1 =  -Vy + Vx - W; // Front-Right
    float m2 = Vy + Vx - W; // Front-Left
    float m3 = Vy - Vx + W; // Rear-Left
    float m4 =  -Vy - Vx + W; // Rear-Right

    // 4. Normalization (Safety check)
    float maxP = max(max(abs(m1), abs(m2)), max(abs(m3), abs(m4)));
    if (maxP > 255) {
      float ratio = 255.0 / maxP;
      m1 *= ratio; m2 *= ratio; m3 *= ratio; m4 *= ratio;
    }

    robotAllmotors((int)m1, (int)m2, (int)m3, (int)m4);
}

void loop() {
  int xu1 = robot.ultrasonicRead(U1);
  int xu3 = robot.ultrasonicRead(U3);
  int xu4 = robot.ultrasonicRead(U4);
  int compassread = 90 - robot.compassRead() + 360;
  if (compassread > 360){
    compassread -= 360;
  }
  

    String msg = Serial3.readStringUntil('/r');
    int ballAngle = msg.toInt();
    Serial.println(ballAngle);
   
   
  
  calculateDrive(150, ballAngle, compassread, 1);
}
  
  


  // 2. Logic Hierarchy
  
//  // TIER 1: Boundary Safety (Highest Priority)
//  if (xu1 < boundary) {
//    robotAllmotors(100, 100, -100, -100); // Move away from left wall
//  } 
//  else if (xu3 < boundary) {
//    robotAllmotors(-100, -100, 100, 100); // Move away from front wall
//  }

  // TIER 2: Strategy (Based on distance from own goal)
  //else 


    
//    if (xu4 > 800) {
//      // ATK Mode: Full Speed
//      calculateDrive(baseSpeed, ballAngle, compassread, 1);
//    } 
//    else if (xu4 < 150) {
//      if(xu1<500){
//        robotAllmotors(100,100,-100,-100); // near the goal
//      }
//      if(xu3<500){
//        robotAllmotors(-100,-100,100,100);
//      }
//      // GOALIE Mode: Much slower for precision/stability
//      calculateDrive(80, ballAngle, compassread , 0.2);
//    } 
//    else {
//      // DEF Mode: Mid Speed
//      calculateDrive(baseSpeed / 2, ballAngle, compassread , 1);
//    }
  
//
  // TIER 3: Stop if no ball seen
//  else {
//    robot.motorStop();
//  }
