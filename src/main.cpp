#include <Spider.h>

using namespace PiLib;
using namespace std;
using namespace SpiderLib;

int main(){
    Spider Spider;

    Spider.Init();

    if(Spider.Init() == E_OK){
        Spider.Raise(25.0);
        /*
                Spider.LegsToIdle();
        if(Spider.LegsToIdle() == E_OK){
            Spider.Raise(25.0);
        }*/
    }

    return 0;
}