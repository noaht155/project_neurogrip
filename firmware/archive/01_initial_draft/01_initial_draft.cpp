//Libraries
//#include <Servo.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// Called with default address 0x40
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

//Define servo behaviour
const uint16_t clenchCCW = 1000;
const uint16_t release = 1500;
const uint16_t openCW = 2000;

//Contraction value function (used for calibration, delete later)
int contractionValue(int emgPin) {
    //Relevant variabales
    int emgValue = 0;
    int numSamples = 3000;
    int totalRead = 0;
    int avgRead = 0; 

    //Generate rolling sum of sensor values
    for (int i = 0; i < numSamples; i++)
    {
        emgValue = analogRead(emgPin);
        totalRead += analogRead;
    }

    //Calculate average of sensor values and finish function
    avgRead = totalReal / numSamples;
    return avgRead;
}
    
//Contraction detection function
bool contractionDetect(int emgPin, int threshhold) {
    //Relevant variabales
    int emgValue = 0;
    int numSamples = 3000;
    int totalRead = 0;
    int avgRead = 0; 

    //Generate rolling sum of sensor values
    for (int i = 0; i < numSamples; i++)
    {
        emgValue = analogRead(emgPin);
        totalRead += analogRead;
    }

    //Calculate average of sensor values
    avgRead = totalReal / numSamples;

    //Compare to threshold to determine if muscle is contracted or not
    if (avgRead < threshold) {
        return true;
    }
    else {
        return false;
    }
}

//Move servos function
void handMove(uint16_t pwmSignal) {
    //Send signal to move hand in direction specified by pwmSignal
    for (uint8_t servoChannel = 0, servoChannel < 5, servoChannel++)
    {
        pwm.WriteMicroseconds(servoChannel, pwmSignal);
    }

    //Wait for hand to reach position
    delay(1000)
    
    //Stop servos
    for (uint8_t servoChannel = 0, servoChannel < 5, servoChannel++)
    {
        pwm.WriteMicroseconds(servoChannel, release);
    }

    //Delay before function ends
    dalay(1000)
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
    Serial.println(contractionValue);
    delay(2000);

    //Start with hand open
    handMove(openCW);
    

    //Check for contraction, if there is none then do not do anything
    do
    {
    delay(1000);
    bool contract = false;
    contract = contractionDetect;
    } while (contract == false);
   
    //Loop will only exit when contraction detected, therefore contract hand
    handMove(contractCCW);
     do
    {
    delay(1000);
    bool contract = true;
    contract = contractionDetect;
    } while (contract == true);
}