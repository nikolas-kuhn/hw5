/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>

#include "mothership.h"

class SeafloorSurvey
{
public:
  explicit SeafloorSurvey(int robotCount);
  void recordDebris(Location location);
  int getSignalStrength(Location location) const;

  // bool hasDebris() const; // EXAMPLE

private:
  std::vector<std::vector<int>> debrisByRobot;

  // int discoveriesRecorded = 0; // EXAMPLE
};
