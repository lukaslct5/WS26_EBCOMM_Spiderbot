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

       cout << "Angle middle Left: " << Spider.StretchLegMiddleSingle() << endl;
       cout << "Angle Leg Left: " << Spider.StretchLegLeftBackSingle() << endl;
       cout << "legPosition: " << Spider.LegCoordinates()[0].x() << ", " << Spider.LegCoordinates()[0].y() << endl;
    }

    return 0;
}