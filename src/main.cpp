#include <Spider.h>
#include <iostream>
#include <bcm2835.h>
#include <cmath>

#include <SpiderServos.h>
#include <Leg.h>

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
    Spider spider;

	// Legs Left
	Leg legLeftFront;
	Leg legLeftMiddle;
	Leg legLeftRear;

	// Legs Right
	Leg legRightFront;
	Leg legRightMiddle;
	Leg legRightRear;

    if(spider.Init() == E_OK){
        delay(2000); 
        spider.raiseManual();
        //Spider.StretchLegMiddleSingle();
        //Spider.StretchLegLeftBackSingle();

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