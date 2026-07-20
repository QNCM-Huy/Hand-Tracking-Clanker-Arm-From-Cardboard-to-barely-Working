#include <cvzone.h>
#include <Servo.h>

SerialData serialData(4,3);

Servo servos[4];
int valsRec[4];
int pins[4]={2,3,4,5};

// Current servo positions
int currentPos[4] = {0, 80, 10, 60};
int targetPos[4]={0,0,0,0};
unsigned long LastStepTime[4]={0,0,0,0};

// Maximum speed (degrees per loop)
int speed[4] = {10, 10, 10, 5};

// Servo limits
int minAngle[4] = {0, 80, 10, 0};
int maxAngle[4] = {180, 99, 180, 60};
unsigned long currentmillis;

void setup()
{
    for(int i=0; i<4; i++){
        servos[i].attach(pins[i]);
        servos[i].write(currentPos[i]);
    }

    serialData.begin(9600);
}

void loop()
{
    currentmillis= millis();
    serialData.Get(valsRec);
    for(int i=0; i<4;i++){
        targetPos[i]=constrain(valsRec[i],minAngle[i],maxAngle[i]);
    }
    Serial.print("Received: ");
    for(int i = 0; i < 4; i++)
    {
        Serial.print(valsRec[i]);
        Serial.print(", ");
    }
        Serial.println(" ");
   
    for(int i =0; i<4;i++){
        if(currentPos[i] != targetPos[i]){
            if(currentmillis - LastStepTime[i] >= speed[i] ){
                LastStepTime[i]=currentmillis;
                currentPos[i] += (currentPos[i]< targetPos[i]) ? 1:-1;
                servos[i].write(currentPos[i]);
            }
        }
    }
    
}
// #include <cvzone.h>
// #include <Servo.h>

// SerialData serialData(4, 3);
// Servo serx;
// Servo sery;
// Servo serz;
// Servo serclaw;

// int valsRec[4];

// void setup() {
//     // Initialize servos
//     serx.attach(2);
//     sery.attach(3);
//     serz.attach(4);
//     serclaw.attach(5);

//     // Set initial positions
//     serx.write(180);
//     sery.write(0);
//     serz.write(0);
//     serclaw.write(0);

//     serialData.begin();
// }

// void loop() {
//     // Receive data from Python
//     serialData.Get(valsRec);

//     // Print received values
//     Serial.print("Received: ");
//     for (int i = 0; i < 4; i++) {
//         Serial.print(valsRec[i]);
//         Serial.print(", ");
//     }
//     Serial.println();

//     // Move servos
//     serx.write(valsRec[0]);
//     sery.write(valsRec[1]);
//     serz.write(valsRec[2]);
//     serclaw.write(valsRec[3]);

//     delay(20);
// }
