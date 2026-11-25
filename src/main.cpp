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

        float 0xmiddleHex = Spider.StretchLegMiddleSingle();
        float 0xleftHex = Spider.StretchLegLeftBackSingle();

       cout << "Angle middle Left: " << std::hex << 0xmiddleHex << endl;
       cout << "Angle Leg Left: " << std::hex << 0xleftHex << endl;
       cout << "legPosition: " << Spider.LegCoordinates()[4].X() << ", " << Spider.LegCoordinates()[4].Y() << ", " << Spider.LegCoordinates()[4].Z() << endl;
              cout << "legPosition: " << Spider.LegCoordinates()[5].X() << ", " << Spider.LegCoordinates()[5].Y() << ", " << Spider.LegCoordinates()[5].Z() << endl;
    }

    return 0;
}