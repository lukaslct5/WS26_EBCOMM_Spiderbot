#include <Spider.h>
#include <iostream>
#include <bcm2835.h>
#include <cmath>

using namespace PiLib;
using namespace std;
using namespace SpiderLib;

int main(){
    Spider Spider;

    if(Spider.Init() == E_OK){
        delay(2000); 
        //Spider.StretchLegs();
        Spider.Raise_Arthur();
        delay(2000);
        Spider.Init();
        delay(2000);
        Spider.raise(25.0);
//        Spider.StretchLegMiddleSingle();
 //       Spider.StretchLegLeftBackSingle();

            cout << "legPosition 1: " << Spider.LegCoordinates()[0].X() << ", " << Spider.LegCoordinates()[0].Y() << ", " << Spider.LegCoordinates()[0].Z() << endl;
            cout << "legPosition 2: " << Spider.LegCoordinates()[1].X() << ", " << Spider.LegCoordinates()[1].Y() << ", " << Spider.LegCoordinates()[1].Z() << endl;
            cout << "legPosition 3: " << Spider.LegCoordinates()[2].X() << ", " << Spider.LegCoordinates()[2].Y() << ", " << Spider.LegCoordinates()[2].Z() << endl;
            cout << "legPosition 4: " << Spider.LegCoordinates()[3].X() << ", " << Spider.LegCoordinates()[3].Y() << ", " << Spider.LegCoordinates()[3].Z() << endl;
            cout << "legPosition 5: " << Spider.LegCoordinates()[4].X() << ", " << Spider.LegCoordinates()[4].Y() << ", " << Spider.LegCoordinates()[4].Z() << endl;
            cout << "legPosition 6: " << Spider.LegCoordinates()[5].X() << ", " << Spider.LegCoordinates()[5].Y() << ", " << Spider.LegCoordinates()[5].Z() << endl;
    }

    return 0;
}