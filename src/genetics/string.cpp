/*
 * string.cpp
 *
 * Date: 01/04/2025 10:05
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <cstdlib>
#include <ctime>
#include "../../include/string.h"
#include "../../include/symbols.h"

namespace genetics {
  std::string String::random_sequence(int depth) {
    std::string sequence;
    
    // Start with a non-terminal.
    sequence.push_back(Symbol::MOVE_FORWARD);

    // Branch or non-terminal?
    if (std::rand() % 2) {
      // Make a rotation, reset the angle, or do neither?
      int action = std::rand() % 3;
      switch (action) {
        case 1:
          sequence.append(random_rotation_sequence());
          break;
        
        case 2:
          sequence.push_back(Symbol::RESET_ANGLE);
          break;

        default:
          break;
      }
      // Terminate the sequence with a non-terminal.
      sequence.push_back(Symbol::MOVE_FORWARD);
    }
    else
      sequence.append(random_branch(depth));

    return sequence;
  }

  std::string String::random_branch(int depth) {
    if (depth == 0)
      return "";

    std::string branch = "";
    branch.push_back(Symbol::START_BRANCH);

    // Branches must always start with a random rotation sequence.
    branch.append(random_rotation_sequence());

    // Angle: Increase, decrease, or keep the same?
    int action = std::rand() % 3;
    switch (action) {
      case 1:
        branch.push_back(Symbol::DECREASE_ANGLE);
        break;

      case 2:
        branch.push_back(Symbol::INCREASE_ANGLE);
        break;

      default:
        break;
    }

    while (true) {
      branch.append(random_sequence(depth - 1));

      // Continue with this branch?
      if (std::rand() % 2)
        break;

      // Reset branching angle?
      if (std::rand() % 2)
        branch.push_back(Symbol::RESET_ANGLE);
    }

    // Terminate the branch and return the result.
    branch.push_back(Symbol::END_BRANCH);
    return branch;
  }

  std::string String::random_rotation_sequence() {
    std::string sequence;

    int yaw;
    int pitch;
    int roll;

    while (sequence.empty()) {
      yaw = 0;
      while (std::rand() % 2)
        yaw += 1;
      while (std::rand() % 2)
        yaw -= 1;
      if (yaw < 0)
        sequence.append(std::string(-yaw, Symbol::YAW_LEFT));
      if (yaw > 0)
        sequence.append(std::string(yaw, Symbol::YAW_RIGHT));

      pitch = 0;
      while (std::rand() % 2)
        pitch += 1;
      while (std::rand() % 2)
        pitch -= 1;
      if (pitch < 0)
        sequence.append(std::string(-pitch, Symbol::PITCH_DOWN));
      if (pitch > 0)
        sequence.append(std::string(pitch, Symbol::PITCH_UP));
    
      roll = 0;
      while (std::rand() % 2)
        roll += 1;
      while (std::rand() % 2)
        roll -= 1;
      if (roll < 0)
        sequence.append(std::string(-roll, Symbol::ROLL_LEFT));
      if (roll > 0)
        sequence.append(std::string(roll, Symbol::ROLL_RIGHT));
    }

    return sequence;
  }
  
  String::String(int target_length, int max_branch_depth) {
    std::srand(std::time(0));
    this->target_length    = target_length;
    this->max_branch_depth = max_branch_depth;
  }

  std::string String::get_random_string() {
    this->string = "";

    while (this->string.size() < this->target_length) {
      // Start with a random rotation sequence?
      if (std::rand() % 2)
        this->string.append(random_rotation_sequence());
      
      this->string.append(random_sequence(this->max_branch_depth));
    }

    return this->string;
  }
}

