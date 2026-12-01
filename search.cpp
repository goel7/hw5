#include "search.h"

#include <algorithm>

namespace
{
  constexpr long long DEBRIS_WEIGHT = 5'000;
  constexpr long long STAY_BONUS = 20'000;
}

Search::Search(Mothership &mothership)
    : mothership(mothership),
      seafloorSurvey(mothership.getRobotCount()),
      robotCount(mothership.getRobotCount()),
      lastSegment(robotCount, TETHER_LENGTH),
      scores(robotCount, 0)
{
  for (const Location &abyss : mothership.getAbysses())
  {
    lastSegment[abyss.robot] = std::min(TETHER_LENGTH, abyss.segment - 1);
  }
}

bool Search::isDone(int robot) const
{
  return mothership.getRobotPosition(robot) >= lastSegment[robot];
}

long long Search::computeScore(int robot) const
{
  int position = mothership.getRobotPosition(robot);
  int signal = seafloorSurvey.getSignalStrength(Location{robot, position});
  return DEBRIS_WEIGHT * signal - position;
}

void Search::addToRanking(int robot)
{
  if (isDone(robot))
  {
    return;
  }
  scores[robot] = computeScore(robot);
  ranking.insert({scores[robot], robot});
}

void Search::removeFromRanking(int robot)
{
  ranking.erase({scores[robot], robot});
}

void Search::updateRanking(int robot)
{
  if (robot == mothership.getActiveRobot())
  {
    return;
  }
  removeFromRanking(robot);
  addToRanking(robot);
}

SearchResult Search::findShipwreck()
{
  for (int robot = 0; robot < robotCount; ++robot)
  {
    addToRanking(robot);
  }

  int active = -1;
  while (true)
  {
    bool needSwitch = active == -1 || isDone(active);
    if (!needSwitch && !ranking.empty())
    {
      needSwitch = ranking.rbegin()->first > computeScore(active) + STAY_BONUS;
    }

    if (needSwitch)
    {
      if (ranking.empty())
      {
        break;
      }
      int previous = active;
      active = ranking.rbegin()->second;
      removeFromRanking(active);
      mothership.switchToRobot(active);
      if (previous != -1)
      {
        addToRanking(previous);
      }
    }

    int position = mothership.getRobotPosition(active);
    int distance = std::min(MAX_SEGMENTS_PER_DRIVE, lastSegment[active] - position);
    DriveResult result = mothership.driveActiveRobot(distance);
    position = mothership.getRobotPosition(active);

    if (result.reason == DriveStopReason::ShipwreckFound)
    {
      return SearchResult{true, Location{active, position}};
    }

    if (result.reason == DriveStopReason::DebrisFound)
    {
      seafloorSurvey.recordDebris(Location{active, position});
      updateRanking((active + 1) % robotCount);
      updateRanking((active + robotCount - 1) % robotCount);
    }
  }

  return SearchResult{false, Location{}};
}