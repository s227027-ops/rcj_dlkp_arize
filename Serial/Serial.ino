#include <PeanutKingSoccerV4.h>
static PeanutKingSoccerV4 robot = PeanutKingSoccerV4();

// Define RX and TX pins for SoftwareSerial (connect to OpenMV)
// Choose any unused pins, e.g. 10 (RX) and 11 (TX)

void setup() {
  Serial.begin(115200);
  Serial3.begin(115200);
  robot.init();
  Serial.print("Hello World.");
  Serial.print("HELLO world");

}

void loop() {
 
    String msg = Serial3.readStringUntil('/r');
    Serial.print("Received:"+String(msg));
    int angle = msg.toInt();
    Serial.println(angle);
   
  
}
