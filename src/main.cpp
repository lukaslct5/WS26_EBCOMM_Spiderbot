#include <Spider.h>
#include <iostream>
#include <bcm2835.h>
#include <cmath>

#include <SpiderServos.h>
#include <Leg.h>
#include <PCA9685.h>

using namespace PiLib;
using namespace std;
using namespace SpiderLib;

void readLegData(){
		/* Front Left */
        cout << "legPosition 1: " << Spider.LegCoordinates()[0].X() << ", " << Spider.LegCoordinates()[0].Y() 
		<< ", " << Spider.LegCoordinates()[0].Z() << endl;
        /* Middle Left */
		cout << "legPosition 2: " << Spider.LegCoordinates()[1].X() << ", " << Spider.LegCoordinates()[1].Y() 
		<< ", " << Spider.LegCoordinates()[1].Z() << endl;
        /* Rear Left */
		cout << "legPosition 3: " << Spider.LegCoordinates()[2].X() << ", " << Spider.LegCoordinates()[2].Y()
		<< ", " << Spider.LegCoordinates()[2].Z() << endl;
        /* Front Right */
        cout << "legPosition 4: " << Spider.LegCoordinates()[3].X() << ", " << Spider.LegCoordinates()[3].Y() 
		<< ", " << Spider.LegCoordinates()[3].Z() << endl;
        /* Middle Right */
        cout << "legPosition 5: " << Spider.LegCoordinates()[4].X() << ", " << Spider.LegCoordinates()[4].Y() 
		<< ", " << Spider.LegCoordinates()[4].Z() << endl;
        /* Rear Right */
        cout << "legPosition 6: " << Spider.LegCoordinates()[5].X() << ", " << Spider.LegCoordinates()[5].Y() 
		<< ", " << Spider.LegCoordinates()[5].Z() << endl;
}

int main(){
    Spider Spider;

	// create the two servo instances
  	m_Servo0 = new PCA9685(0x41);
  	m_Servo1 = new PCA9685(0x40);

	// Legs Left; Left = true
	Leg legLeftFront;
	legLeftFront(std::uint8_t 15, std::uint8_t 14, std::uint8_t 13, true, this);
	Leg legLeftMiddle;
	legLeftMiddle(std::uint8_t 12, std::uint8_t 11, std::uint8_t 10, true, this);	
	Leg legLeftRear;
	legLeftRear(std::uint8_t 9, std::uint8_t 8, std::uint8_t 31, true, this);

	// Legs Right
	Leg legRightFront;
	legRightFront(std::uint8_t 16, std::uint8_t 17, std::uint8_t 18, false, this);
	Leg legRightMiddle;
	legRightMiddle(std::uint8_t 19, std::uint8_t 20, std::uint8_t 21, false, this);
	Leg legRightRear;
	legRightRear(std::uint8_t 22, std::uint8_t 23, std::uint8_t 27, false, this);
	
	// set servo conditions
  	m_Servo0->SetPWMFrequency(50);
  	m_Servo1->SetPWMFrequency(50);

    if(Spider.Init() == E_OK){
        delay(2000); 
        Spider.raiseManual();
        //Spider.StretchLegMiddleSingle();
        //Spider.StretchLegLeftBackSingle();

		delay(1000);
		// setAngle(float inner, float middle, float outer);
		// angle inner is neutral at 90
     	// angle middle is neutral at 90
      	// angle outer is neutral at 0 (right) or 180 (left)
		legLeftMiddle.setAngle(90, 20, 180);
		legRightMiddel.setAngle(90,20,0);
		
        //debugging
		readLegData();

	}

    return 0;
}