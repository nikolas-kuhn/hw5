/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"
#include <algorithm>
SeafloorSurvey::SeafloorSurvey(int robotCount) : debrisByRobot(robotCount) {

}
void SeafloorSurvey::recordDebris(Location location)
{
  auto& positions = debrisByRobot[location.robot];
  if (positions.empty() || positions.back() != location.segment) {
    positions.push_back(location.segment);
  }
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  int robotCount = static_cast<int>(debrisByRobot.size());
  if (robotCount == 0) {
    return 0;
  }
  int firstSegment = location.segment - SIGNAL_RANGE;
  int lastSegment = location.segment + SIGNAL_RANGE;

  //count debris on one robots path
  auto countOnPath = [&](int robot) {
    const auto& positions = debrisByRobot[robot];
    auto first = std::lower_bound(positions.begin(), positions.end(), firstSegment);
    auto afterLast = std::upper_bound(positions.begin(), positions.end(), lastSegment);
    return static_cast<int>(afterLast - first);
  };

  //count robots own path/neighbors
  int signal = countOnPath(location.robot);

  if(robotCount > 1) {
    int leftRobot = (location.robot + robotCount - 1) % robotCount;
    signal += countOnPath(leftRobot);
  }
    if(robotCount > 2) {
      int rightRobot = (location.robot + 1) % robotCount;
      signal += countOnPath(rightRobot);
    }
    return signal;
}



/* EXAMPLE
bool SeafloorSurvey::hasDebris() const
{
  return !debrisLocations.empty();
}
*/