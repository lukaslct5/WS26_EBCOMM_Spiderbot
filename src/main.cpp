#include <Spider.h>
#include <iostream>
#include <bcm2835.h>
#include <cmath>

using namespace PiLib;
using namespace std;
using namespace SpiderLib;

int main(){
    Spider Spider;

    Spider.Init();

    if(Spider.Init() == E_OK){
        delay(5000);
        Spider.StretchLegMiddleSingle();
        Spider.StretchLegLeftBackSingle();

        float middleHex = Spider.StretchLegMiddleSingle();
        float leftHex = Spider.StretchLegLeftBackSingle();

        int middle = lround(middleHex);
        int left = lround(leftHex);

       cout << "Angle middle Left: " << showbase << hex << middle << dec << endl;
       cout << "Angle Leg Left: " << showbase << hex << left << dec << endl;
       cout << "legPosition: " << Spider.LegCoordinates()[4].X() << ", " << Spider.LegCoordinates()[4].Y() << ", " << Spider.LegCoordinates()[4].Z() << endl;
              cout << "legPosition: " << Spider.LegCoordinates()[5].X() << ", " << Spider.LegCoordinates()[5].Y() << ", " << Spider.LegCoordinates()[5].Z() << endl;
    }

    return 0;
}