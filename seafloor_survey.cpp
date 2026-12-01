#include "seafloor_survey.h"

#include <algorithm>

SeafloorSurvey::SeafloorSurvey(int robotCount)
    : robotCount(robotCount), debrisByRobot(robotCount)
{
}

void SeafloorSurvey::recordDebris(Location location)
{
  debrisByRobot[location.robot].push_back(location.segment);
}

int SeafloorSurvey::countNearby(int robot, int segment) const
{
  const std::vector<int> &segments = debrisByRobot[robot];
  auto first = std::lower_bound(segments.begin(), segments.end(), segment - SIGNAL_RANGE);
  auto last = std::upper_bound(segments.begin(), segments.end(), segment + SIGNAL_RANGE);
  return static_cast<int>(last - first);
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  int left = (location.robot + robotCount - 1) % robotCount;
  int right = (location.robot + 1) % robotCount;

  int strength = countNearby(location.robot, location.segment);
  if (left != location.robot)
  {
    strength += countNearby(left, location.segment);
  }
  if (right != location.robot && right != left)
  {
    strength += countNearby(right, location.segment);
  }
  return strength;
}