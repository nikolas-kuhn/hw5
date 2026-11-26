/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"
#include <vector>
#include <algorithm>
#include <set>
#include <utility>

Search::Search(Mothership &mothership)
    : mothership(mothership), seafloorSurvey(mothership.getRobotCount())
// , robotSelector(mothership, seafloorSurvey) /* EXAMPLE
{
}

SearchResult Search::findShipwreck()
{
  /* TOY APPROACH - Depth First Search - (CHANGE OR REPLACE) */
  int robotCount = mothership.getRobotCount();
  std::vector<int> lastSafeSegment(robotCount, TETHER_LENGTH);
  for (const Location& abyss : mothership.getAbysses()) {
    lastSafeSegment[abyss.robot] = std::min(lastSafeSegment[abyss.robot], abyss.segment - 1);
  }
  std::set<std::pair<double, int>> candidates;
  std::vector<double> priorities(robotCount);

    auto updatePriority = [&](int robot) {
      //remove robots old priority entry
      candidates.erase({priorities[robot], robot});
      int position = mothership.getRobotPosition(robot);
      //finished robots are done
      if(position >= lastSafeSegment[robot]) {
        return;
      }
      int signal = seafloorSurvey.getSignalStrength({robot, position});

      //smaller numbers get picked first
      priorities[robot] = (position + 1000.0) / (1.0 + signal);

      candidates.insert({priorities[robot], robot});
    };
    //put every unifinished bot into the candidate set
    for(int robot = 0; robot < robotCount; ++robot) {
      updatePriority(robot);
    }
    while(!candidates.empty()) {
      int robot = candidates.begin()->second;
      candidates.erase(candidates.begin());

      mothership.switchToRobot(robot);

      int target = std::min(lastSafeSegment[robot], mothership.getRobotPosition(robot) + 500);
      while(mothership.getRobotPosition(robot) < target) {
        int distance = std::min(MAX_SEGMENTS_PER_DRIVE, target - mothership.getRobotPosition(robot));

        DriveResult result = mothership.driveActiveRobot(distance);
        if(result.reason == DriveStopReason::ShipwreckFound) {
          return SearchResult{
            true, Location{robot, mothership.getRobotPosition(robot)}
          };
          
        }
        if (result.reason == DriveStopReason::DebrisFound) {
          seafloorSurvey.recordDebris(
            {robot, mothership.getRobotPosition(robot)});
            if (robotCount > 1) {
              updatePriority((robot + robotCount - 1) % robotCount);
            }
            if(robotCount > 2) {
              updatePriority((robot + 1) % robotCount);
            }
        }
      }
    
    updatePriority(robot);
  }
  return SearchResult{false, Location{}};
}
