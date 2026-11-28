/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>

Search::Search(Mothership &mothership)
    : mothership(mothership),
      seafloorSurvey(mothership.getRobotCount()),
      lastSegment(mothership.getRobotCount(), TETHER_LENGTH),
      priority(mothership.getRobotCount(), 0)
// , robotSelector(mothership, seafloorSurvey) /* EXAMPLE
{
}

SearchResult Search::findShipwreck()
{
  computeLimits();

  for(int robot = 0; robot < mothership.getRobotCount(); ++robot){
    if(mothership.getRobotPosition(robot) < lastSegment[robot]){
      addCandidate(robot);
    }
  }

  while(candidates.size() > 0){
    const Candidate best = *candidates.rbegin();
    const int robot = best.second;
    candidates.erase(best);

    if(driveTurn(robot)){
      return SearchResult{true, Location{robot, mothership.getRobotPosition(robot)}};
    }

    if(mothership.getRobotPosition(robot) < lastSegment[robot]){
      addCandidate(robot);
    }
  }

  return SearchResult{false, Location{}};
}

void Search::computeLimits()
{
  for(const Location &abyss : mothership.getAbysses()){
    lastSegment[abyss.robot] = std::min(lastSegment[abyss.robot], abyss.segment - 1);
  }
}

long long Search::computePriority(int robot) const
{
  const int position = mothership.getRobotPosition(robot);
  const long long signal = seafloorSurvey.getSignalStrength({robot, position});
  return signal * DEBRIS_BONUS - position;
}

void Search::addCandidate(int robot)
{
  priority[robot] = computePriority(robot);
  candidates.insert({priority[robot], robot});
}

void Search::refreshCandidate(int robot)
{
  if(candidates.count({priority[robot], robot}) == 0){
    return;
  }
  candidates.erase({priority[robot], robot});
  addCandidate(robot);
}

bool Search::driveTurn(int robot)
{
  if(mothership.getActiveRobot() != robot){
    mothership.switchToRobot(robot);
  }

  const int count = mothership.getRobotCount();
  const int target = std::min(lastSegment[robot], mothership.getRobotPosition(robot) + SEGMENTS_PER_TURN);

  while(mothership.getRobotPosition(robot) < target){
    const int distance = target - mothership.getRobotPosition(robot);
    const DriveResult result = mothership.driveActiveRobot(std::min(MAX_SEGMENTS_PER_DRIVE, distance));
    if(result.reason == DriveStopReason::ShipwreckFound){
      return true;
    }

    if(result.reason == DriveStopReason::DebrisFound){
      seafloorSurvey.recordDebris({robot, mothership.getRobotPosition(robot)});

      refreshCandidate((robot + count - 1) % count);
      refreshCandidate((robot + 1) % count);
    }
  }

  return false;
}
