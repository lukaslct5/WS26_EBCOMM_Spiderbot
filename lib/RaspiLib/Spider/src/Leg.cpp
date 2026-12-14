#include "Leg.h"

#include "SpiderServos.h"

#include <cmath>
#include <iostream>

const float PI = 3.14159265f; 

using namespace SpiderLib;
using namespace PiLib;
using namespace std;

namespace {
const Vector3D manualRaiseAngles(90.f, 20.f, 50.f);
}

// Individuelle Kalibrierungsparameter pro Bein
struct LegCalibration
{
    // Korrektur der Grundstellung in Grad
    float innerOffset;
    float middleOffset;
    float outerOffset;

    // Verstärkung des Bewegungsausschlags
    float innerFactor;
    float middleFactor;
    float outerFactor;

    // Individuelle Winkelgrenzen
    float innerMin;
    float innerMax;

    float middleMin;
    float middleMax;

    float outerMin;
    float outerMax;
};

// Kalibrierungswerte für alle sechs Beine -------------------------------------------------------------------------
const LegCalibration calibration[6] =
{
    // Offsets:           Faktoren:          Winkelgrenzen:
    // Inner Middle Outer Inner Middle Outer Inner    Middle    Outer
    //                                       Min Max  Min Max   Min Max

    {0.f, 0.f, 0.f,       2.0f, 1.2f, 1.f,     0,180,  -90,90,   0,180}, // Rechts vorne
    {0.f, 0.f, 0.f,       1.0f, 1.2f, 1.f,     0,180,  -90,90,   0,180}, // Rechts Mitte
    {0.f, 0.f, 0.f,       1.5f, 1.2f, 1.f,     0,180,  -90,90,   0,180}, // Rechts hinten

    {0.f, 0.f, 0.f,       1.5f, 1.2f, 1.f,     0,180,  -90,90,   0,180}, // Links vorne
    {0.f, 0.f, 0.f,       1.0f, 1.2f, 1.f,     0,180,  -90,90,   0,180}, // Links Mitte
    {0.f, 0.f, 0.f,       2.0f, 1.2f, 1.f,     0,180,  -90,90,   0,180}  // Links hinten
};

//------------------------------------------------------------------------------------------------------------------

Leg::Leg(uint8_t inner, uint8_t middle, uint8_t outer, bool left, SpiderServos *callback) : 
  m_inner(inner), m_middle(middle), m_outer(outer), m_left(left), m_callback(callback)
{ }

Leg::~Leg()
{ }

ErrorCode Leg::setAngle(float inner, float middle, float outer)
{
  // inner servos and middle servos have offset of 90
  // inner servo is already recognized in transformation, delivers 90 for idle
  // middle must be corrected

//----------------------------------------------------------------------------------------------------

  // Ursprüngliche Sollwinkel für die Kinematik sichern
  const Vector3D requestedAngles(inner, middle, outer);

  // Bein anhand des inneren Servokanals identifizieren
  int legIndex = -1;

  switch (m_inner)
  {
      case 15: legIndex = 0; break; // Rechts vorne
      case 12: legIndex = 1; break; // Rechts Mitte
      case  9: legIndex = 2; break; // Rechts hinten

      case 16: legIndex = 3; break; // Links vorne
      case 19: legIndex = 4; break; // Links Mitte
      case 22: legIndex = 5; break; // Links hinten
  }

  // Individuelle Korrektur der drei Gelenkwinkel -----------------------------------------------------
  if (legIndex >= 0)
  {
      const LegCalibration &cal = calibration[legIndex];

      // Horizontale Rotation korrigieren
      inner = manualRaiseAngles.X()
            + (inner - manualRaiseAngles.X()) * cal.innerFactor
            + cal.innerOffset;

      // Mittleres Gelenk korrigieren
      middle = manualRaiseAngles.Y()
             + (middle - manualRaiseAngles.Y()) * cal.middleFactor
             + cal.middleOffset;

      // Äußeres Gelenk korrigieren
      outer = manualRaiseAngles.Z()
            + (outer - manualRaiseAngles.Z()) * cal.outerFactor
            + cal.outerOffset;


      // Individuelle Winkelüberprüfung

      if (inner < cal.innerMin || inner > cal.innerMax)
          return E_INVALID_PARAM;

      if (middle < cal.middleMin || middle > cal.middleMax)
          return E_INVALID_PARAM;

      if (outer < cal.outerMin || outer > cal.outerMax)
          return E_INVALID_PARAM;

  } // Ende der individuellen Kalibrierung ------------------------------------------------------------


  // Globale Winkelüberprüfung
  if (!isfinite(inner) || !isfinite(middle) || !isfinite(outer))
      return E_INVALID_PARAM;

  if (inner < 0. || inner > 180.)
      return E_INVALID_PARAM;

  if (middle < -90. || middle > 90.)
      return E_INVALID_PARAM;

  if (outer < 0. || outer > 180.)
      return E_INVALID_PARAM;

//---------------------------------------------------------------------------------------------------

  if (m_callback)
  {
      ErrorCode err = m_callback->SetServoAngle(m_inner, inner);
      if (err != E_OK) return err;


      // ==============================================================
      // DEBUG: WINKELÜBERWACHUNG ALLER SECHS INNEREN SERVOS
      // ==============================================================

      // Kleinsten Winkel jedes Beins speichern
      static float minAngle[6] =
      {
          180.f, 180.f, 180.f, 180.f, 180.f, 180.f
      };

      // Größten Winkel jedes Beins speichern
      static float maxAngle[6] =
      {
          0.f, 0.f, 0.f, 0.f, 0.f, 0.f
      };

      // Bezeichnungen der sechs Beine
      const char* legNames[6] =
      {
          "Rechts vorne",
          "Rechts Mitte",
          "Rechts hinten",
          "Links vorne",
          "Links Mitte",
          "Links hinten"
      };

      if (legIndex >= 0)
      {
          // Kleinsten bisher angeforderten Winkel aktualisieren
          if (inner < minAngle[legIndex])
              minAngle[legIndex] = inner;

          // Größten bisher angeforderten Winkel aktualisieren
          if (inner > maxAngle[legIndex])
              maxAngle[legIndex] = inner;

          // Gesamten Rotationsausschlag berechnen
          float angleRange =
              maxAngle[legIndex] - minAngle[legIndex];

          // Winkel im Terminal ausgeben
          std::cout << legNames[legIndex]
                    << " | Soll: " << requestedAngles.X()
                    << " | Aktuell: " << inner
                    << " | Min: " << minAngle[legIndex]
                    << " | Max: " << maxAngle[legIndex]
                    << " | Ausschlag: " << angleRange
                    << " Grad"
                    << "\n ========================="
                    << std::endl;
      }

      // ==============================================================
      // ENDE DEBUG
      // ==============================================================


      err = m_callback->SetServoAngle(m_middle, (float) ((m_left) ? 90. + middle : 90 - middle));
      if (err != E_OK) return err;

      // take care of left/right here
      err = m_callback->SetServoAngle(m_outer, (float)((m_left) ? 180. - outer : outer));
      if (err != E_OK) return err;

      // Ursprüngliche Sollwinkel für die Kinematik beibehalten
      m_angles = requestedAngles;

      return E_OK;
  }

  return E_NOT_INIT;
}

ErrorCode Leg::stretch()
{
  ErrorCode err = setAngle(0.,0.,0.);
  if (err == E_OK)
    m_legPosition = anglesToLegPosition(getAngles());

  return err;
}

ErrorCode Leg::Manualraise()
{
  ErrorCode err = setAngle(manualRaiseAngles);
  if (err == E_OK)
    m_legPosition = anglesToLegPosition(getAngles());

  return err;
}

Vector3D Leg::manualRaisePosition()
{
  return anglesToLegPosition(manualRaiseAngles);
}

ErrorCode Leg::idlePosition()
{
  Vector3D idle(140.,0.,0.);
  return gotoLegPosition(idle);
}

ErrorCode Leg::gotoLegPosition(const Vector3D &pos)
{
  Vector3D angles = legPositionToAngles(pos);
  ErrorCode err = setAngle(angles);
  if (err != E_OK) return err;
  m_legPosition = anglesToLegPosition(angles);
  return E_OK;
}

// transformation functions
Vector3D Leg::legPositionToAngles(const Vector3D &position)
{
  float inner = 0., middle = 0., outer = 0.;

  inner = PI/2.f - atan2(position.Y(), position.X());

  float proj_x = Leg1Len * sin(inner);
  float proj_y = Leg1Len * cos(inner);
  float proj_z = 0.;

  float len23 = sqrt((position.X() - proj_x) * (position.X() - proj_x) + 
                     (position.Y() - proj_y) * (position.Y() - proj_y) + 
                     (position.Z() - proj_z) * (position.Z() - proj_z));

  if (!isfinite(len23) || len23 < fabs(Leg2Len-Leg3Len)-0.001f || len23 > Leg2Len+Leg3Len+0.001f || position.X() < 0)
    return Vector3D(NAN,NAN,NAN);

  float w = limit( (position.Z() - proj_z) / len23, -1., 1. );
  float v = limit( (Leg2Len*Leg2Len + len23*len23 - Leg3Len*Leg3Len)/(2*Leg2Len*len23), -1., 1.);
  float u = limit( (Leg2Len*Leg2Len + Leg3Len*Leg3Len-len23*len23)/(2*Leg2Len*Leg3Len), -1., 1.);

  middle = asin(w) - acos(v);
  outer = PI - acos(u);

  // now convert to degrees
  inner = inner * 180.f / PI;
  middle = middle * 180.f / PI;
  outer = outer * 180.f / PI;

  return Vector3D(inner, middle, outer);
}

Vector3D Leg::anglesToLegPosition(const Vector3D &angles)
{
  float inner = angles.X() * PI / 180.f;
  float middle = angles.Y() * PI / 180.f;
  float outer = angles.Z() * PI / 180.f;

  float x = Leg3Len * sin(inner) * cos(middle + outer) + Leg2Len * sin(inner) * cos(middle) + Leg1Len * sin(inner);
  float y = Leg3Len * cos(inner) * cos(middle + outer) + Leg2Len * cos(inner) * cos(middle) + Leg1Len * cos(inner);
  float z = Leg3Len * sin(middle + outer) + Leg2Len * sin(middle);

  return Vector3D(x, y, z);
}