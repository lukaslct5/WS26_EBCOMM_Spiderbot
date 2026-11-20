#include "PCA9685test.h"

#include <RaspiLib.h>
#include <PCA9685.h>

#include <iostream>

using namespace PiLib;
using namespace std;

void doPCA9685SimpleTest()
{
  PCA9685 myDevice(0x40);

  cout << "initialized PCA9685 device 0x41" << endl;

  cout << "setting PWM frequency to 1000" << endl;
  // check frequency
  myDevice.SetPWMFrequency(1000);

  cout << "setting duty cycle to 0 on, 2048 off" << endl;
  myDevice.SetPWM(8, 0, 2048);

  cout << "waiting for 10 secs" << endl;  

  for (int i=0; i<10; i++)
  {
    Utils::delay_ms(1000);
    cout << ".";
  }

  cout << "  - done" << endl;

}

void moveLeg()
{
  PCA9685 myDevice(0x41);
  PCA9685 myDevice2(0x40);

  cout << "initialized PCA9685 device 0x41" << endl;

  cout << "setting PWM frequency to 50 Hz for Servos" << endl;
  // check frequency
  myDevice.SetPWMFrequency(50);
  myDevice2.SetPWMFrequency(50);

  cout << "Leg 1 ";
  myDevice.SetServoAngle(15, 0.);
  myDevice.SetServoAngle(14, 90.);
  myDevice.SetServoAngle(13, 90.);

  cout << "Leg 2 ";
  myDevice.SetServoAngle(12, 0.);
  myDevice.SetServoAngle(11, 90.);
  myDevice.SetServoAngle(10, 90.);

  cout << "Leg 3 ";
  myDevice.SetServoAngle(9, 0.);
  myDevice.SetServoAngle(8, 90.);
  myDevice.SetServoAngle(31, 90.);

  cout << "Leg 4 ";
  myDevice.SetServoAngle(16, 0.);
  myDevice.SetServoAngle(17, 90.);
  myDevice.SetServoAngle(18, 90.);

  cout << "Leg 5 ";
  myDevice.SetServoAngle(19, 0.);
  myDevice.SetServoAngle(20, 90.);
  myDevice.SetServoAngle(21, 90.);

  cout << "Leg 6 ";
  myDevice.SetServoAngle(22, 0.);
  myDevice.SetServoAngle(23, 90.);
  myDevice.SetServoAngle(27, 90.);
}