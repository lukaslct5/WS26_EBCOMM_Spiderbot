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
        Spider.StretchLegsSingle();
/*        if(Spider.LegsToIdle() == E_OK){
            Spider.Raise(25.0);
        }*/
    }

    return 0;
}