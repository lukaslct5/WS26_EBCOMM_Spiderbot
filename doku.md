## 25.11.26

## Progress
Bot hats geschafft aufzustehen. Leider gehartcoded weil Probleme mit
```
Raise(); und  moveLegs(m_legCoordinates);
```
Haben leider gottes Chat mal gefragt, nur Bullshit mit 
```
run(0,0); (restlichen Parameter sind bereits gegeben)
```
zu finden in Spider.h.

## Info
## Servos
```
ErrorCode err = setAngle(90.,20.,50.);
```
Aus leg.cpp. <br>
...(90, 20, 50); <br>
**90**: Innere Servor zum ansteuern für oben/unten des großen Beines. <br>
**20**: Mittlere Servor zum ansteuern für links rechts Neigung. <br>
**50**: Äußere Servor zum ansteuern für oben/unten des kleinen Beines. <br>

## Spider.md
Leg3 wird nie korrekt angesteuert????
```
Leg3: left back
Servo1: #9, 90°
Servo2: #8, 90°
Servo3: #31, 0°
```
wobei die Servos nur von 0-15 und 16-31 gehen. Leg 3 ist aufgeteilt auf zwei.
---
Der Bot weiß zu jeder Zeit die genauen Maße seiner Beine sowie die derzeitige Position der Beine. 

## Eigene Funktionen
Kann man hinzufügen wie man will, akzeptiert er ohne Probleme. Siehe Leg.cpp, Leg.h.


## main.cpp in src/main.cpp
Test-Code zum Aufstehen von Spidey.
```
raiseManual() 
```
wurde von mir erstellt damit die vorhandenen Fkt nicht belegt werden und es übersichtlich bleibt.

## world.h
Zeigt die Indexe der Beine an, nummeriert von 0 bis 5.
Notwendig um die 
```
LegCoordinates()[0].X()...Y...Z
```
 zu verwenden und somit die Koordinaten auszugeben. 

 ## Spider.cpp & Spider.h
 Wir haben es nicht geschafft die Funktionen
 ```
 Raise();
 moveLegs(m_legCoordinates);
```
zu verwenden. Da streikts immer, nicht am compilen sondern der Roboter zuckt nur und das wars. Wissen nicht wieso, haben uns den Code angeschaut und was für 1-2h probiert, aber mehr als zucken geht net.

```
rrorCode Spider::raiseManual()
{
  if (! m_Servo0) return E_NOT_INIT;

  // if servos are init, we also have the legs
  m_leftMiddle->Manualraise();
  m_rightMiddle->Manualraise();
  m_leftBack->Manualraise();
  m_rightBack->Manualraise();
  m_leftFront->Manualraise();
  m_rightFront->Manualraise();

  return E_OK;
}


ErrorCode Spider::StretchLegMiddleSingle(){
  m_leftMiddle->stretch();

  return E_OK;
}

ErrorCode Spider::StretchLegLeftBackSingle(){
  m_leftBack->stretch();

  return E_OK;
}
```
sind Test-Codes von mir die in main.cpp verwendet wurden.

## Leg.cpp
```
ErrorCode Leg::setAngle(float inner, float middle, float outer)
{
  // inner servos and middle servos have offset of 90
  // inner servo is already recognized in transformation, delivers 90 for idle
  // middle must be corrected
  ...
}
```
Wichtige Info zu den Beinen in den Kommentaren.
In Leg.cpp ist auch 
```
ErrorCode Leg::stretch()
oder
ErrorCode Leg::Manualraise()
```
zu finden.
