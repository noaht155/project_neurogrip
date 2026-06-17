//Libraries
//#include <Servo.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// Called with default address 0x40
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

//Define servo behaviour
const uint16_t clenchCCW = 1000;
const uint16_t release = 1450;
const uint16_t openCW = 2000;

//Contraction value function (used for calibration, delete later)
int contractionValue() {
    //Relevant variabales
    int emgValue = 0;
    int numSamples = 3000;
    int totalRead = 0;
    int avgRead = 0; 

    //Generate rolling sum of sensor values
    for (int i = 0; i < numSamples; i++)
    {
        emgValue = analogRead(A0);
        totalRead += emgValue;
    }

    //Calculate average of sensor values and finish function
    avgRead = totalRead / numSamples;
    return avgRead;
}
    
//Contraction detection function
bool contractionDetect(int threshold) {
    //Relevant variabales
    int emgValue = 0;
    int numSamples = 3000;
    int totalRead = 0;
    int avgRead = 0; 

    //Generate rolling sum of sensor values
    for (int i = 0; i < numSamples; i++)
    {
        emgValue = analogRead(A0);
        totalRead += emgValue;
    }

    //Calculate average of sensor values
    avgRead = totalRead / numSamples;

    //Compare to threshold to determine if muscle is contracted or not
    if (avgRead < threshold) {
        return false;
    }
    else {
        return true;
    }
}

//Move servos function
void handMove(uint16_t pwmSignal) {
    //Send signal to move hand in direction specified by pwmSignal
    for (uint8_t servoChannel = 0; servoChannel < 5; servoChannel++)
    {
        pwm.writeMicroseconds(servoChannel, pwmSignal);
    }

    //Wait for hand to reach position
    delay(1000);
    
    //Stop servos
    for (uint8_t servoChannel = 0; servoChannel < 5; servoChannel++)
    {
        pwm.writeMicroseconds(servoChannel, release);
    }

    //Delay before function ends
    delay(1000);
}


void setup() {
    //Set data transmission rate
    Serial.begin(9600);

    //Initilize PWM board
    pwm.begin();
    pwm.setPWMFreq(60);
    delay(10);
}

void loop() {

    //The following code is for tesing the EMG for calibrating threshold
    //value, once this is done, it should be commented out
    //Serial.println(contractionValue());
    
    Serial.println(analogRead(A0));
    delay(100);

    //Start with hand open
    //handMove(openCW);
    
    bool contract = false;

    //Check for contraction, if there is none then do not do anything
   // do
    //{
      //delay(1000);
      //contract = false;
      //contract = contractionDetect(60);
      //Serial.println(contractionDetect(2));
      //Serial.println("wait for clench");
      //Serial.println(contractionValue());
    //} while (contract == false);
   
    //Loop will only exit when contraction detected, therefore contract hand
    //handMove(clenchCCW);

    //do
    //{
      //delay(1000);
    //   contract = true;
    //   contract = contractionDetect(1);
    //   Serial.println(contractionDetect(2));
    //   Serial.println("wait for release");
    //   Serial.println(analogRead(A0));
    //} while (contract == true);
}