#include "Spider.h"
#include "world.h"

#include <RaspiLib.h>
#include <Utils.h>

// servos
#include <PCA9685.h>

// spider
#include "Leg.h"

#include <fstream>

#include <cmath>
const float PI = 3.14159265f; 

using namespace PiLib;
using namespace std;
using namespace SpiderLib;

Spider::Spider()
{ }

Spider::~Spider()
{ }

ErrorCode Spider::Init()
{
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
  m_Servo0->SetPWMFrequency(50);
  m_Servo1->SetPWMFrequency(50);

  // now create the legs
  m_rightFront = new Leg(15,14,13,false,this);
  m_rightMiddle = new Leg(12,11,10,false,this);
  m_rightBack = new Leg(9,8,31,false,this);

  m_leftFront = new Leg(16,17,18,true,this);
  m_leftMiddle = new Leg(19,20,21,true,this);
  m_leftBack = new Leg(22,23,27,true,this);

  // move legs to idle position - only this one direct
  m_leftFront->idlePosition();
  m_rightFront->idlePosition();
  m_leftBack->idlePosition();
  m_rightBack->idlePosition();
  m_leftMiddle->idlePosition();
  m_rightMiddle->idlePosition();

  err = InitLegs(); // set coordinates
  if (err != E_OK)
  {
    cleanup();
    return err;
  }

  // and move legs to idle position
  return moveLegs(m_legCoordinates);
}

ErrorCode Spider::InitLegs()
{
  // we have 6 points
  m_legCoordinates.resize(6);
  m_liftFoot = c_liftFoot;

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
  m_leftMiddle->stretch();
  m_rightMiddle->stretch();
  m_leftBack->stretch();
  m_rightBack->stretch();
  m_leftFront->stretch();
  m_rightFront->stretch();

  return E_OK;
}

ErrorCode Spider::raiseManual(bool dryRun)
{
  if (m_legCoordinates.size() != 6 || (!dryRun && !m_Servo0)) return E_NOT_INIT;

  const std::pair<LegPosition, Leg *> legs[] = {
    {LeftMiddle, m_leftMiddle}, {RightMiddle, m_rightMiddle},
    {LeftBack, m_leftBack}, {RightBack, m_rightBack},
    {LeftFront, m_leftFront}, {RightFront, m_rightFront}
  };
  const Vector3D target = Leg::manualRaisePosition();
  for (const auto &entry : legs)
  {
    if (!dryRun)
    {
      const ErrorCode error = entry.second->Manualraise();
      if (error != E_OK) return error;
    }
    const Vector3D &position = dryRun ? target : entry.second->getLegPosition();
    m_legCoordinates[entry.first] = WorldTransformation::LegToWorld(position, entry.first);
  }

  // In the manual stance, positive Z extends the leg toward the ground.
  m_liftFoot = -c_liftFoot;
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

  // TODO: this is only for testing, remove later!
  m_leftFront->idlePosition();
  m_rightFront->idlePosition();
  m_leftBack->idlePosition();
  m_rightBack->idlePosition();
  m_leftMiddle->idlePosition();
  m_rightMiddle->idlePosition();

  // make sure our internal coordinates match
  InitLegs();
  moveLegs(m_legCoordinates);

  // stand up
  Raise();
  moveLegs(m_legCoordinates);

  // maybe for later: check current position and move one leg after the other back to idle position
  // we may just end up in the middle of a step
  // and want to restore stable position without getting unstable

  return E_OK;
}

ErrorCode Spider::SetServoAngle(uint8_t channel, float angle)
{
  if (! m_Servo0) return E_NOT_INIT;

  ErrorCode err = E_OK;

  if (channel < 16)
    err = m_Servo0->SetServoAngle(channel, angle);
  else
    err = m_Servo1->SetServoAngle(channel-16, angle);

  return err;
}

void Spider::cleanup()
{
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
  ErrorCode err = E_OK;

  return err;
}

// turn spider in clockwise direction, negative angle -> counterclockwise
PiLib::ErrorCode Spider::Turn(int angle)
{
  ErrorCode err = E_OK;

  return err;
}

ErrorCode Spider::moveLegs(const PointArray &points)
{
  static int count = 0;
  if (points.size() != 6) return E_INVALID_PARAM;
  PointArray local(6);
  WorldTransformation::getLegCoordinates(points, local);
  Leg model(0,0,0,false,nullptr);
  // Validate all six targets before writing any servo command.
  for (int i=0; i<6; ++i)
  {
    auto a = model.legPositionToAngles(local[i]);
    if (!isfinite(a.X()) || !isfinite(a.Y()) || !isfinite(a.Z()) ||
        a.X()<0 || a.X()>180 || a.Y()<-90 || a.Y()>90 ||
        a.Z()<0 || a.Z()>180)
    {
      cerr << "Unreachable target for leg " << i << endl;
      return E_INVALID_PARAM;
    }
  }
  if (m_Servo0)
  {
    Leg* legs[] = {m_rightFront,m_rightMiddle,m_rightBack,
                   m_leftFront,m_leftMiddle,m_leftBack};
    for (int i=0; i<6; ++i)
    {
      auto err=legs[i]->gotoLegPosition(local[i]);
      if (err!=E_OK)
      {
        cerr << "Servo error on leg " << i << ": " << err << endl;
        return err;
      }
    }
  }
  dumpCoordinates(count++,points);
  return E_OK;
}

ErrorCode Spider::TestMiddleLegs()
{
  if (!m_Servo0 || m_legCoordinates.size()!=6) return E_NOT_INIT;
  const PointArray home=m_legCoordinates;
  for (auto leg : {RightMiddle,LeftMiddle})
  {
    cout << (leg==RightMiddle ? "RightMiddle" : "LeftMiddle") << endl;
    for (int axis=0; axis<2; ++axis)
    {
      for (int step=0; step<=60; ++step)
      {
        float t=step/60.f;
        float amount=0.5f*(1.f-cos(2.f*PI*t));
        PointArray target=home;
        const auto& p=home[leg];
        target[leg]=Vector3D(p.X(),p.Y()+(axis==1 ? 15.f*amount : 0.f),
                             p.Z()+(axis==0 ? m_liftFoot*amount : 0.f));
        auto err=moveLegs(target);
        if(err!=E_OK) return err;
        m_legCoordinates=target;
        Utils::delay_ms(40);
      }
      Utils::delay_ms(500);
    }
  }
  return E_OK;
}

ErrorCode Spider::Raise(float value_mm)
{
  m_liftFoot = c_liftFoot;
  // check z coordinates and set to negative raise value

  if (value_mm < - 80.) value_mm = -80.;
  if (value_mm > 80.) value_mm = 80.;

  for (int i=0; i<6; i++)
  {
    float x = m_legCoordinates[i].X();
    float y = m_legCoordinates[i].Y();
    
    m_legCoordinates[i] = Vector3D(x, y, - value_mm);
  }

  return E_OK;
}

// move the spider
// later: return false if stopped
bool Spider::run(float dx, float dy, int speed_ms, float angle, int gait)
{
  if (m_legCoordinates.size()!=6 || !isfinite(dx) || !isfinite(dy) || !isfinite(angle)) return false;
  // allow maximum move 35 mm per cycle 
  float x = limit(dx, -35, 35);
  float y = limit(dy, -35, 35);

  int delay = 1;  // 1 ms minimum
  if (speed_ms > 64) delay = speed_ms / 64;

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

void Spider::calcStep(Vector3D &pos, const XYType &delta,
                      float Z, LegPosition leg, int part)
{
    const int frames = c_steps / 2;

    bool isTripodA = (leg == RightFront ||
                      leg == RightBack ||
                      leg == LeftMiddle);

    bool swing = (part < frames)
                 ? isTripodA
                 : !isTripodA;

    const int phase = part % frames;

    float before = phase / static_cast<float>(frames);
    float after = (phase + 1) / static_cast<float>(frames);

    // Sanfte Beschleunigung und Abbremsung
    auto smooth = [](float t)
    {
        if (t < 0.f) t = 0.f;
        if (t > 1.f) t = 1.f;

        return 0.5f * (1.f - cos(PI * t));
    };

    auto progress = [&](float t)
{
    return smooth(t);
};

auto lift = [&](float t)
{
    return 0.5f * (1.f - cos(2.f * PI * t));
};

    float shift = (swing ? 1.f : -1.f)
                  * c_steps
                  * (progress(after) - progress(before));

    float liftFactor = 1.0f;

if (leg == RightFront)
{
    liftFactor = 2.0f;    // Kompensation für ein schwaches rechts vorderes Bein
}

float dz = swing
           ? m_liftFoot * liftFactor *
             (lift(after) - lift(before))
           : 0.f;

    float swingFactor = 0.6f;

if (leg == RightFront)    // Kompensation für die Streckung des rechten vorderen beins!
{
    swingFactor = 1.0f;
}

pos = Vector3D(
    pos.X() + delta.first * shift * swingFactor,
    pos.Y() + delta.second * shift * swingFactor,
    pos.Z() + dz
);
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
      z = z + 18* m_liftFoot/c_steps;
    }
    else if (part < c_steps/9)
    {
      x = x + 30*delta.first;
      y = y + 30*delta.second;
    }
    else if (part < c_steps / 6)
    {
      z = z - 18* m_liftFoot/c_steps;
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
