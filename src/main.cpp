#include <Spider.h>
#include <RaspiLib.h>
#include <Utils.h>
#include <ErrorCode.h>

#include <iostream>

using namespace PiLib;
using namespace SpiderLib;
using std::cout;
using std::cerr;
using std::endl;

static bool check(ErrorCode err, const char* what){
	if(err != E_OK){
		cerr << "Error @ " << what << "(Code " << err << ")" << endl;
		return false;
	}
	return true;
}

	// Spider starten. Init() ruft intern RaspiLib::Startup() auf,
	//    initialisiert beide PCA9685 (0x40/0x41, 50 Hz), erzeugt die 6 Beine
	//    und fährt sie in die Idle-Position. Programm muss als root laufen.


int main(){
	Spider spider;

	if (!check(spider.Init(), "Spider::Init")){
	return 1;
	}
	Utils::delay_ms(1000);

	// Aufstehen: LegsToIdle() setzt Idle-Koordinaten und hebt den Körper (Raise)
	if(!check(spider.LegsToIdle(), "LegsToIdle")){
		return 1;
	}
	Utils::delay_ms(1000);

	// Aufräumen
	RaspiLib::Shutdown();
	return 0;
}