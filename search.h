#pragma once

#include <utility>
#include <vector>

#include "mothership.h"
#include "seafloor_survey.h"
#include "trees.h"

class Search
{
public:
  explicit Search(Mothership &mothership);

  SearchResult findShipwreck();

private:
  Mothership &mothership;

  SeafloorSurvey seafloorSurvey;

  int robotCount;
  std::vector<int> lastSegment;
  std::vector<long long> scores;
  AVLSet<std::pair<long long, int>> ranking;

  bool isDone(int robot) const;
  long long computeScore(int robot) const;
  void addToRanking(int robot);
  void removeFromRanking(int robot);
  void updateRanking(int robot);
};