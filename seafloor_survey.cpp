/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"

#include <algorithm>

SeafloorSurvey::SeafloorSurvey(int robotCount) : debrisByRobot(robotCount)
{

}
void SeafloorSurvey::recordDebris(Location location)
{
  debrisByRobot[location.robot].push_back(location.segment);
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  const int count = static_cast<int>(debrisByRobot.size());
  const int left = (location.robot + count - 1) % count;
  const int right = (location.robot + 1) % count;

  int signal = countNearby(location.robot, location.segment);
  if(left != location.robot){
    signal += countNearby(left, location.segment);
  }
  if(right != location.robot && right != left){
    signal += countNearby(right, location.segment);
  }
  return signal;
}

int SeafloorSurvey::countNearby(int robot, int segment) const
{
  const std::vector<int> &debris = debrisByRobot[robot];
  const auto first = std::lower_bound(debris.begin(), debris.end(), segment - SIGNAL_RANGE);
  const auto last = std::upper_bound(first, debris.end(), segment + SIGNAL_RANGE);
  return static_cast<int>(last - first);
}

