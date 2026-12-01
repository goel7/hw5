#pragma once

#include <vector>

#include "mothership.h"

class SeafloorSurvey
{
public:
  explicit SeafloorSurvey(int robotCount);

  void recordDebris(Location location);
  int getSignalStrength(Location location) const;

private:
  int robotCount;
  std::vector<std::vector<int>> debrisByRobot;

  int countNearby(int robot, int segment) const;
};