#include "Spider.h"
#include "world.h"

#include <RaspiLib.h>
#include <Utils.h>

// servos
#include <PCA9685.h>

// spider
#include "Leg.h"

#include <fstream>
#include <iostream>

#include <cmath>
const float PI = 3.14159265f; 

using namespace PiLib;
using namespace std;
using namespace SpiderLib;

Spider::Spider()
{ }

Spider::~Spider()
{ cleanup(); }

ErrorCode Spider::Init()
{
  if (m_Servo0) return E_OK;
  bool isOk = RaspiLib::Startup();
  if (! isOk) return E_NOT_INIT;
 
  // create the two servo instances
  m_Servo0 = new PCA9685(0x41);
  m_Servo1 = new PCA9685(0x40);

  ErrorCode err = m_Servo0->Init();
  if (err != E_OK)
  {
    cleanup();
    return err;
  }

  err = m_Servo1->Init();
  if (err != E_OK)
  {
    cleanup();
    return err;
  }

  // set servo conditions
  // Both controllers were initialized at 50 Hz.

  // now create the legs
  m_rightFront = new Leg(15,14,13,false,this);
  m_rightMiddle = new Leg(12,11,10,false,this);
  m_rightBack = new Leg(9,8,31,false,this);

  m_leftFront = new Leg(16,17,18,true,this);
  m_leftMiddle = new Leg(19,20,21,true,this);
  m_leftBack = new Leg(22,23,27,true,this);

  err = InitLegs();
  if (err != E_OK) { cleanup(); return err; }
  err = moveLegs(m_legCoordinates);
  if (err != E_OK) { cleanup(); return err; }

  return E_OK;
}

ErrorCode Spider::InitLegs()
{
  // we have 6 points
  m_legCoordinates.resize(6);

  // set leg ccordinates
  m_legCoordinates[RightFront] = RightFrontPosition;
  m_legCoordinates[RightMiddle] = RightMiddlePosition;
  m_legCoordinates[RightBack] = RightBackPosition;
  m_legCoordinates[LeftFront] = LeftFrontPosition;
  m_legCoordinates[LeftMiddle] = LeftMiddlePosition;
  m_legCoordinates[LeftBack] = LeftBackPosition;

  return E_OK;
}

ErrorCode Spider::Reset()
{
  return E_NOT_IMPLEMENTED;
}

ErrorCode Spider::StretchLegs()
{
  if (! m_Servo0) return E_NOT_INIT;

  // if servos are init, we also have the legs
  Leg* legs[] = {m_leftMiddle,m_rightMiddle,m_leftBack,m_rightBack,m_leftFront,m_rightFront};
  for (auto leg : legs) {
    auto err=leg->stretch();
    if(err!=E_OK) return err;
  }
  syncCoordinates();

  return E_OK;
}

ErrorCode Spider::raiseManual()
{
  if (m_legCoordinates.size()!=6) return E_NOT_INIT;
  if (!m_Servo0) {
    Leg model(0,0,0,false,nullptr);
    auto local=model.anglesToLegPosition(Vector3D(90,20,50));
    PointArray target(6);
    for(int i=0;i<6;++i) target[i]=WorldTransformation::LegToWorld(local,static_cast<LegPosition>(i));
    return moveLegs(target);
  }

  Leg* legs[] = {m_rightFront,m_rightMiddle,m_rightBack,m_leftFront,m_leftMiddle,m_leftBack};
  Vector3D start[6];
  for (int i=0;i<6;++i) start[i]=legs[i]->getAngles();
  for (int step=1;step<=60;++step) {
    float t=step/60.f;
    for (int i=0;i<6;++i) {
      auto a=start[i];
      ErrorCode err=legs[i]->setAngle(a.X()+(90-a.X())*t,a.Y()+(20-a.Y())*t,a.Z()+(50-a.Z())*t);
      if (err!=E_OK) return err;
    }
    syncCoordinates();
    Utils::delay_ms(30);
  }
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

ErrorCode Spider::LegsToIdle()
{
  if (! m_Servo0) return E_NOT_INIT;

  InitLegs();
  return moveLegs(m_legCoordinates);
}

ErrorCode Spider::SetServoAngle(uint8_t channel, float angle)
{
  if (!m_Servo0 || !m_Servo1) return E_NOT_INIT;
  if (channel >= 32) return E_INVALID_PARAM;

  ErrorCode err = E_OK;

  if (channel < 16)
    err = m_Servo0->SetServoAngle(channel, angle);
  else
    err = m_Servo1->SetServoAngle(channel-16, angle);

  return err;
}

void Spider::cleanup()
{
  delete m_leftFront; m_leftFront = nullptr;
  delete m_leftMiddle; m_leftMiddle = nullptr;
  delete m_leftBack; m_leftBack = nullptr;
  delete m_rightFront; m_rightFront = nullptr;
  delete m_rightMiddle; m_rightMiddle = nullptr;
  delete m_rightBack; m_rightBack = nullptr;

  delete m_Servo0;
  m_Servo0 = nullptr;
  delete m_Servo1;
  m_Servo1 = nullptr;
}

// the main loop
void Spider::work()
{

}

// start walking with default speed
PiLib::ErrorCode Spider::Walk(int speed)
{
  return E_NOT_IMPLEMENTED;
}

// turn spider in clockwise direction, negative angle -> counterclockwise
PiLib::ErrorCode Spider::Turn(int angle)
{
  return E_NOT_IMPLEMENTED;
}

void Spider::syncCoordinates()
{
  Leg* legs[] = {m_rightFront,m_rightMiddle,m_rightBack,m_leftFront,m_leftMiddle,m_leftBack};
  m_legCoordinates.resize(6);
  for(int i=0;i<6;++i) m_legCoordinates[i]=WorldTransformation::LegToWorld(legs[i]->getLegPosition(),static_cast<LegPosition>(i));
}

ErrorCode Spider::moveLegs(const PointArray &points)
{
  PointArray local;
  if (!WorldTransformation::getLegCoordinates(points,local)) return E_INVALID_PARAM;
  Leg validator(0,0,0,false,nullptr);
  for (const auto& p: local) {
    auto a=validator.legPositionToAngles(p);
    if (!isfinite(a.X()) || !isfinite(a.Y()) || !isfinite(a.Z()) ||
        a.X()<0 || a.X()>180 || a.Y()<-90 || a.Y()>90 || a.Z()<0 || a.Z()>180) return E_INVALID_PARAM;
  }
  if (!m_Servo0) { m_legCoordinates=points; return E_OK; }
  Leg* legs[] = {m_rightFront,m_rightMiddle,m_rightBack,m_leftFront,m_leftMiddle,m_leftBack};
  for(int i=0;i<6;++i) {
    ErrorCode err=legs[i]->gotoLegPosition(local[i]);
    if(err!=E_OK) { cerr << "Leg " << i << " error " << err << endl; return err; }
  }
  m_legCoordinates=points;
  return E_OK;
}

ErrorCode Spider::Raise(float value_mm)
{
  if (m_legCoordinates.size()!=6) return E_NOT_INIT;
  if (!isfinite(value_mm) || value_mm<0 || value_mm>80) return E_INVALID_PARAM;
  PointArray start=m_legCoordinates;
  for(int step=1;step<=40;++step) {
    PointArray target=start;
    for(int i=0;i<6;++i) target[i]=Vector3D(start[i].X(),start[i].Y(),start[i].Z()+(-value_mm-start[i].Z())*step/40.f);
    ErrorCode err=moveLegs(target);
    if(err!=E_OK) return err;
    if(m_Servo0) Utils::delay_ms(30);
  }
  return E_OK;
}

// move the spider
// later: return false if stopped
bool Spider::run(float dx, float dy, int speed_ms, float angle, int gait)
{
  if(m_legCoordinates.size()!=6 || !isfinite(dx) || !isfinite(dy) || !isfinite(angle) || (gait!=1 && gait!=2)) return false;
  // allow maximum move 35 mm per cycle 
  float x = limit(dx, -35, 35);
  float y = limit(dy, -35, 35);

  int delay = 1;  // 1 ms minimum
  if (speed_ms > c_steps) delay = speed_ms / c_steps;

  int Z = 40;

  float z = (float)Z / (float)c_steps;

  // deep copy
  PointArray point = m_legCoordinates;
  
  // for a given angle we only change y
  if (angle != 0.) x = 0.;

  vector<XYType> xy;
  xy.resize(6);
  xy[0] = xy[1] = xy[2] = xy[3] = xy[4] = xy[5] = XYType(0.f, 0.f);

  for (int i=0; i<6; ++i)
  {
    float x1, y1;
    x1 = (point[i].X() * cos(angle / 180. * PI) + point[i].Y() * sin(angle / 180. * PI) - point[i].X() + x) / (float)c_steps;
    y1 = (-point[i].X() * sin(angle / 180. * PI) + point[i].Y() * cos(angle / 180. * PI) - point[i].Y() + y) / (float)c_steps;
    xy[i] = XYType(x1, y1);
  }

  if (x == 0. && y == 0. && angle == 0.)
  {
    return moveLegs(m_legCoordinates)==E_OK;
  }

  if (gait == 1)
  {
    for (int j = 0; j<c_steps; j++)
    {
      calcStep(point[RightFront], xy[RightFront], Z, RightFront, j);
      calcStep(point[RightMiddle], xy[RightMiddle], Z, RightMiddle, j);
      calcStep(point[RightBack], xy[RightBack], Z, RightBack, j);
      calcStep(point[LeftFront], xy[LeftFront], Z, LeftFront, j);
      calcStep(point[LeftMiddle], xy[LeftMiddle], Z, LeftMiddle, j);
      calcStep(point[LeftBack], xy[LeftBack], Z, LeftBack, j);

      if (moveLegs(point)!=E_OK) return false;
      // make sure we know where our legs are if we break
      m_legCoordinates = point;

      // maybe put all feet back to the floor as well
      if (checkObstacle()) return false;

      Utils::delay_ms(delay);
    }
  }

  else
  {
    int whichLeg[] = {LeftFront, RightBack, LeftMiddle, RightFront, RightMiddle, LeftBack};

    for (int i=0; i<6; i++)
    {
      for (int j=0; j<c_steps/6; j++)
      {
        calcStep2(point[RightFront], xy[RightFront], RightFront, j, whichLeg[i] == RightFront);
        calcStep2(point[RightMiddle], xy[RightMiddle], RightMiddle, j, whichLeg[i] == RightMiddle);
        calcStep2(point[RightBack], xy[RightBack], RightBack, j, whichLeg[i] == RightBack);
        calcStep2(point[LeftFront], xy[LeftFront], LeftFront, j, whichLeg[i] == LeftFront);
        calcStep2(point[LeftMiddle], xy[LeftMiddle], LeftMiddle, j, whichLeg[i] == LeftMiddle);
        calcStep2(point[LeftBack], xy[LeftBack], LeftBack, j, whichLeg[i] == LeftBack);

        if (moveLegs(point)!=E_OK) return false;
        // make sure we know where our legs are if we break
        m_legCoordinates = point;

        // maybe put all feet back to the floor as well
        if (checkObstacle()) return false;

        Utils::delay_ms(delay);
      }
    }
  }

  // if we did well we should end up in (almost) idle position

  return true;
}

void Spider::calcStep(Vector3D &pos, const XYType &delta, float Z, LegPosition leg, int part)
{
  // make sure we do not violate borders
  if (part < 0) part = 0;
  if (part >= c_steps) part = c_steps-1;

  float x = pos.X();
  float y = pos.Y();
  float z = pos.Z();

  bool isTriple1 = (leg == RightFront || leg == RightBack || leg == LeftMiddle);

  // movement happens in 8 categories
  if (part < c_steps / 8)
  {
    if (isTriple1)
    {
      x = x - 4*delta.first;
      y = y - 4*delta.second;
    }
    else
    {
      x = x + 8*delta.first;
      y = y + 8*delta.second;
      z = z + c_liftFoot/c_steps * 8;
    }
  }
  else if (part < 2*c_steps / 8)
  {
    if (isTriple1)
    {
      x = x - 4*delta.first;
      y = y - 4*delta.second;
    }
    else
    {
      z = z - c_liftFoot/c_steps * 8;
    }
  }
  else if (part < 3*c_steps / 8)
  {
    if (isTriple1)
    {
      z = z + c_liftFoot/c_steps * 8;
    }
    else
    {
      x = x - 4*delta.first;
      y = y - 4*delta.second;
    }
  }
  else if (part < 5*c_steps / 8)
  {
    if (isTriple1)
    {
      x = x + 8*delta.first;
      y = y + 8*delta.second;
    }
    else
    {
      x = x - 4*delta.first;
      y = y - 4*delta.second;
    }
  }
  else if (part < 6*c_steps / 8)
  {
    if (isTriple1)
    {
      z = z - c_liftFoot/c_steps * 8;
    }
    else
    {
      x = x - 4*delta.first;
      y = y - 4*delta.second;
    }
  }
  else if (part < 7*c_steps / 8)
  {
    if (isTriple1)
    {
      x = x - 4*delta.first;
      y = y - 4*delta.second;
    }
    else
    {
      z = z + c_liftFoot/c_steps * 8;
    }
  }
  else
  {
    if (isTriple1)
    {
      x = x - 4*delta.first;
      y = y - 4*delta.second;
    }
    else
    {
      x = x + 8*delta.first;
      y = y + 8*delta.second;

      z = z - c_liftFoot/c_steps * 8;
    }
  }

  pos = Vector3D(x, y, z);
}

void Spider::calcStep2(PiLib::Vector3D &pos, const XYType &delta, LegPosition leg, int part, bool other)
{
  if (part < 0) part = 0;
  if (part >= c_steps) part = c_steps-1;

  float x = pos.X();
  float y = pos.Y();
  float z = pos.Z();

  if (other)
  {
    if (part < c_steps/18)
    {
      z = z + 18* c_liftFoot/c_steps;
    }
    else if (part < c_steps/9)
    {
      x = x + 30*delta.first;
      y = y + 30*delta.second;
    }
    else if (part < c_steps / 6)
    {
      z = z - 18* c_liftFoot/c_steps;
    }
  }
  else
  {
    x = x - 2*delta.first;
    y = y - 2*delta.second;
  }

  pos = Vector3D(x, y, z);
}


bool Spider::checkObstacle()
{
  // later: check camera and ultrasound distance

  // no obstacle encountered
  return false;
}

void Spider::dumpCoordinates(int line, const PointArray &points)
{
  ofstream ofs("LegCoordinates.csv", (line > 0) ? ofstream::app : ofstream::trunc);

  ofs << line << ";" << points[RightFront].X() << ";" << points[RightFront].Y() << ";" << points[RightFront].Z() << ";" <<
      points[RightMiddle].X() << ";" << points[RightMiddle].Y() << ";" << points[RightMiddle].Z() << ";" <<
      points[RightBack].X() << ";" << points[RightBack].Y() << ";" << points[RightBack].Z() << ";" <<
      points[LeftFront].X() << ";" << points[LeftFront].Y() << ";" << points[LeftFront].Z() << ";" <<
      points[LeftMiddle].X() << ";" << points[LeftMiddle].Y() << ";" << points[LeftMiddle].Z() << ";" <<
      points[LeftBack].X() << ";" << points[LeftBack].Y() << ";" << points[LeftBack].Z() << endl;
  ofs.close();
}
