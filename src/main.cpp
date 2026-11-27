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
	Spider Spider;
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
  	//m_Servo0 = new PCA9685(0x41);
  	//m_Servo1 = new PCA9685(0x40);

	// Legs Left; Left = true
	SpiderLibSpider::Leg legLeftFront(15, 14, 13, true, &Spider);
	SpiderLibSpider::Leg legLeftMiddle(12, 11,  10, true, &Spider);
	SpiderLibSpider::Leg legLeftRear(9,8,31, true, &Spider);

	// Legs Right
	SpiderLibSpider::Leg legRightFront( 16,  17, 18, false, &Spider);
	SpiderLibSpider::Leg legRightMiddle( 19, 20, 21, false, &Spider);
	SpiderLibSpider::Leg legRightRear( 19, 20, 21, false, &Spider);
	
	// set servo conditions
  	//m_Servo0->SetPWMFrequency(50);
  	//m_Servo1->SetPWMFrequency(50);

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
		legRightMiddle.setAngle(90,20,0);
		
        //debugging
		readLegData();

	}

    return 0;
}