/**
  --- Day 2: Fulminating Farmland ---
 You ride the train to its first stop: a large farm surrounded by fields. The
 Elves explain that you're not actually here for anything the farm grows;
 apparently, this farm also collects thunder from passing storms. This explains
 the surprisingly rumbly crates being loaded onto the train.

 In an attempt to distance yourself from the noise, you take a walk and explore
 some of the farm. After a few minutes, you come across some Elves tinkering
 with an interesting-looking robot.

 From a brief conversation, you learn that the robot's job is to follow a long
 series of colorful waypoints, automatically watering, fertilizing, and weeding
 as it travels. The Elves are trying to figure out how far the robot's current
 program will take it.

 The waypoints appear in a repeating pattern of six colors: red (r), orange (o),
 yellow (y), green (g), blue (b), and violet (v). The robot starts at a red
 waypoint. So, the first few waypoints look like this:

 roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv...
 The robot has a program (your puzzle input) which tells it which color of
 waypoint to go to next. The robot always goes to the very next waypoint of the
 indicated color. So, if the robot were at a red waypoint, an instruction of o
 would cause it to travel a distance of 1 (to the waypoint directly in front of
 it), while an instruction of r would cause it to travel a distance of 6 before
 it found the next red waypoint.

 For example, using ^ to mark the robot's current position, suppose the robot
 had a program of obbvb:

 roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
 ^ initial robot position

 roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
  ^ robot travels distance 1 to next orange waypoint

 roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
     ^ robot travels distance 3 to next blue waypoint

 roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
           ^ robot travels distance 6 to next blue waypoint

 roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
            ^ robot travels distance 1 to next violet waypoint

 roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
                 ^ robot travels distance 5 to next blue waypoint
 After these instructions, the robot has traveled a total distance of 16.

 Here are a few more examples:

 A robot with program roygbv would travel a total distance of 11.
 A robot with program vbgyor would travel a total distance of 30.
 A robot with program vvvvvv would travel a total distance of 35.
 However, the robot's actual program is much longer. Starting at a red waypoint,
 what distance would the program cause the robot to travel?

 --- Part Two ---
 Unfortunately, you've confirmed the Elves' suspicions: this program simply
 won't take the robot far enough.

 The Elves would just give the robot a longer program, but some of the keys on
 their keyboard are broken, so they can't type the letters they need. The only
 thing they can do is rearrange the colors in the existing program.

 However, they do know a trick for making the robot travel long distances.
 Whenever the robot is about to move, it should always get the instruction that
 would cause it to move the furthest. So, if the robot is at an orange waypoint,
 it would be best if the robot's next instruction were o (for distance 6); if
 there aren't any o instructions left, the next-best instruction would be r (for
 distance 5), and so on.

 So, your job is to rearrange the colors in the robot's program so that each
 color causes the robot to move as far as possible. For example, suppose the
 robot had an initial program of rybryb:

 The robot starts at a red waypoint.
 The first instruction in the rearranged program could be r (distance 6), y
 (distance 2), or b (distance 4), so the first instruction should be r. The next
 instruction could again be r (distance 6), y (distance 2), or b (distance 4),
 so the next instruction should be r. Next, there are no more r instructions
 left to use; the options are y (distance 2) or b (distance 4). So, the next
 instruction should be b. Now, the options are b (distance 6) or y (distance 4),
 so the next instruction should again be b. Finally, the only instructions left
 are all y, so the last two instructions will both be y (distance 4, then
 distance 6). So, the program rybryb could be rearranged into rrbbyy, giving a
 total distance of 32.

 Here are a few more examples:

 The program vrvbvg could be rearranged into rvvvbg, a total distance of 33.
 The program groovyyoyo could be rearranged for a total distance of 55.
 The program roygbvroygbvroygbv could be rearranged for a total distance of 103.
 Use the Elves' trick to rearrange the instructions in the program. Starting at
 a red waypoint, what distance would the rearranged program cause the robot to
 travel?
 */

#include <algorithm>
#include <iostream>
#include <ostream>
#include <string>
#include <unordered_map>
#include <vector>

const int MAX_DISTANCE = 6;
const std::unordered_map<char, int> letterToNum = {
    {'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6},
};

int getDistance(char fromChar, char toChar) {

  int from = letterToNum.at(fromChar);
  int to = letterToNum.at(toChar);

  if (from == to) {
    return MAX_DISTANCE;
  }

  // when to is less than from, we have to take a ride across the whole set of
  // waypoints
  if (to < from) {
    to += MAX_DISTANCE;
  }

  int distance = from - to;

  // todo: could i improve to not have this logic?
  if (distance < 0) {
    distance *= -1;
  }

  return distance;
}

int getRealDistance(const std::string &input) {
  int result = 0;
  // roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv

  char currentPosition = 'r';
  for (size_t i = 0; i < input.size(); i++) {
    result += getDistance(currentPosition, input.at(i));
    currentPosition = input.at(i);
  }
  return result;
}

struct Possible {
  size_t index;
  char letter;
  int distance;
  bool empty;
};

void printVector(const std::vector<size_t> &items) {
  for (size_t i = 0; i < items.size(); i++) {
      std::cout << items.at(i) << ", ";
      std::cout << std::endl;
  }
}
bool vectorIntContains(const std::vector<size_t> &items, size_t item) {

    std::cout << "checking for: " << item <<std::endl;
  for (size_t i = 0; i < items.size(); i++) {
    if (items[i] == item) {
      return true;
    }
  }
  return false;
}

int getMaxDistance(const std::string &input) {
  std::string sortedInput = input;

  // sort so that r is always at the beginning
  std::sort(sortedInput.begin(), sortedInput.end(), [](char a, char b) {
    return letterToNum.at(b) > letterToNum.at(a);
  });

  std::cout << "SORTED: " << sortedInput << std::endl;

  std::string distancedInput;

  char prev = 'r';

  Possible possible;
  possible.distance = 0;
  std::vector<size_t> visited;

  for (size_t i = 0; i < sortedInput.size(); i++) {
    if (vectorIntContains(visited, i)) {
      std::cout << "im skipping: " << i << std::endl;
      continue;
    }

    char current = sortedInput.at(i);
    int distance = getDistance(prev, current);

    if (distance > possible.distance) {
      possible.index = i;
      possible.distance = distance;
      possible.letter = current;
    }

    // if we're at the last element
    if (sortedInput.size() - 1 == i) {
        std::cout << "we got the last element" <<std::endl;
      // it means that our possible is actually an actual max distance
      visited.push_back(possible.index);
      distancedInput += possible.letter;
      prev = possible.letter;

      // if we have not visited everything we keep going from the beginning
      if (visited.size() != sortedInput.size()) {

        i = -1;
      }
    }
  }

  std::cout << "DISTANCED: " << distancedInput << std::endl;

  return getRealDistance(distancedInput);
}

int main() {
  std::string finalInput =
      "ygrvvrygryygggroogvyvygyryvvrygyvorooovggrovvyggyooggyvygrygyryoyygryryr"
      "ygogrorygyrgygogvrggrogyyvgorggoggrryrrgrgyyrrogyrygryyvyyrygvoroyyrrygr"
      "yyooyrygyyryoyvgyyrvgvrygggvyoggvgyogrvgyyvvgoygyggvrgvvrryyyggyryvyvovy"
      "ggroyryyyogrryygygyrgyyvgvggggrvyorrrvyyygoryrgogyyyrryyoyoyvryoyooyrgyo"
      "orrggyggyyoggyoggogvyggrgoovyygyrygoygygyvvrgrrvrgrgrvgvyoyygrogovryygoy"
      "gygvyggggrvyrgrgggyyryryyyyryvygrgrrorgoyyrorvgygggoryyoyrryrggyvoggrrgy"
      "yoyggoyyyyorrgoygoogyryrvryvggygrgrrggyyrrgorygrgyyyyvyvrryrogyvgrvvrygg"
      "vgyogryyvoggvyyryrgorrorryrgrrgvygorrrvyrgyyoyyogyyoggvyvgrgoovrryrrrroy"
      "oygyygvvgrvyorrgvgyvyvgyrrrryrgyogyogyoyryvyoyvyryyggorryrrvygyvyyygroyg"
      "rvggyrrgyvyyrrrgvrrggyyvggvgrorrryorvrgrgyvryoorygoygoyyrvvgryyyryyryggv"
      "vvrrvgogyryorogrgrrrrryoygyyyrrgrryyyvvgvrorgyvgyvyogryryyrvgyyrgyovygyv"
      "rgryggggyggyyrgggggoyyyygrrgryryyyvryorygyvvgrgrgvgogyygyvyryryyogggryyr"
      "rygygyygvgrryvorryoygyooryorrrgoyyyvoyyvgvryygrygvoygvyryyvyygggyvoorgog"
      "ygyrorvvrrrryryggyyogrvvr";

  std::cout << "Found: " << getRealDistance(finalInput) << std::endl;

  std::string input = "vrvbvg";

  // PART 2

  std::cout << "=====================" << std::endl;
  std::cout << "PART 2:" << std::endl;
  int maxDistance = getMaxDistance(input);
  std::cout << "rearranged: " << maxDistance << std::endl;

  return 0;
}
