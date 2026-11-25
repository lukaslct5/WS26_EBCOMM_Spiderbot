#include <Spider.h>
#include <iostream>
#include <bcm2835.h>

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

        middleHex = Spider.StretchLegMiddleSingle();
        leftHex = Spider.StretchLegLeftBackSingle();

       cout << "Angle middle Left: " << std::hex << middleHex << endl;
       cout << "Angle Leg Left: " << std::hex << leftHex << endl;
       //cout << "legPosition: " << Spider.LegCoordinates()[0].X() << ", " << Spider.LegCoordinates()[0].Y() << ", " << Spider.LegCoordinates()[0].Z() << endl;
       cout <<  "Servor1 leg1 Ang: " << getAngles() << endl;
       cout <<  "Servor1 leg1 Pos: " << anglesToLegPosition() << endl;
    }

    return 0;
}