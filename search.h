/*
 * STUDENT CODE - EDIT THIS FILE
 * Keep the class name and required interface.
 * Otherwise, add or change any data members or
 * member functions.
 */

#pragma once

#include <utility>
#include <vector>


#include "mothership.h"
#include "seafloor_survey.h"
#include "trees.h"


class Search
{
public:
  explicit Search(Mothership &mothership); // REQUIRED

  SearchResult findShipwreck(); // REQUIRED

private:
  Mothership &mothership; // REQUIRED

  SeafloorSurvey seafloorSurvey; // OPTIONAL


  using Candidate = std::pair<long long, int>;

  static constexpr int SEGMENTS_PER_TURN = 2000;
  static constexpr int DEBRIS_BONUS = 500;

  std::vector<int> lastSegment;
  std::vector< long long> priority;
  AVLSet<Candidate> candidates;

  void computeLimits();
  long long computePriority(int robot) const;
  void addCandidate(int robot);
  void refreshCandidate(int robot);
  bool driveTurn(int robot);
};
