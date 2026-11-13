#include <RaspiLib.h>
#include <PCA9685.h>

#include <iostream>

using namespace PiLib;
using namespace std;

// channels 0..15  -> PCA9685 0x41
// channels 16..31 -> PCA9685 0x40 (channel - 16)
void servoCheck()
{
  PCA9685 chip0(0x41);
  PCA9685 chip1(0x40);
  chip0.SetPWMFrequency(50);
  chip1.SetPWMFrequency(50);

  cout << "enter: <channel 0..31> <angle 0..180>   (q to quit)" << endl;

  while (true)
  {
    int channel;
    float angle;

    cout << "> ";
    if (!(cin >> channel >> angle)) break;   // 'q' or bad input ends the loop
    if (channel < 0 || channel > 31) { cout << "bad channel" << endl; continue; }

    ErrorCode err = (channel < 16) ? chip0.SetServoAngle(channel, angle)
                                   : chip1.SetServoAngle(channel - 16, angle);

    cout << "channel " << channel << " -> " << angle
         << ((err == E_OK) ? " ok" : " ERROR") << endl;
  }
}


/*
Leg (Spider.md)	Inner (swing)	Middle (up/down)	Outer (end)	Outer rest
1 left front	    15	            14	              13	        0
2 left middle	     12	            11	              10	        0
3 left back	        9	              8	                31	      0
4 right front     	16	          17	              18	        180
5 right middle	    19	          20	              21	        180
6 right back	      22	          23	              27	        180

*/