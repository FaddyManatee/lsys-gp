/*
 * string.cpp
 *
 * Date: 01/04/2025 10:05
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include "include/string.h"
#include "include/symbols.h"
#include "../utils/include/random.h"

namespace genetics {
  std::string String::random_sequence(int depth) {
    std::string sequence;
    
    // Start with a non-terminal.
    sequence.push_back(Symbol::MOVE_FORWARD);

    // Branch or non-terminal?
    if (utils::Random::random_int(0, 1)) {
      // Make a rotation, reset the angle, or do neither?
      int action = utils::Random::random_int(0, 2);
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
    else {
      sequence.append(random_branch(depth));
    }

    return sequence;
  }

  std::string String::random_branch(int depth) {
    if (depth == 0)
      return "";

    std::string branch = "";
    branch.push_back(Symbol::BRANCH_START);

    // Branches must always start with a random rotation sequence.
    branch.append(random_rotation_sequence());

    // Angle: Increase, decrease, or keep the same?
    int action = utils::Random::random_int(0, 2);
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
      if (utils::Random::random_int(0, 1))
        break;

      // Reset branching angle?
      if (utils::Random::random_int(0, 1))
        branch.push_back(Symbol::RESET_ANGLE);
    }

    // Terminate the branch and return the result.
    branch.push_back(Symbol::BRANCH_END);
    return branch;
  }

  std::string String::random_rotation_sequence() {
    std::string sequence;

    int yaw;
    int pitch;
    int roll;

    while (sequence.empty()) {
      // Generate a yaw rotation sequence of random length.
      yaw = 0;
      while (utils::Random::random_int(0, 1))
        yaw += 1;
      while (utils::Random::random_int(0, 1))
        yaw -= 1;

      if (yaw < 0)
        sequence.append(std::string(-yaw, Symbol::YAW_LEFT));
      if (yaw > 0)
        sequence.append(std::string(yaw, Symbol::YAW_RIGHT));

      // Generate a pitch rotation sequence of random length.
      pitch = 0;
      while (utils::Random::random_int(0, 1))
        pitch += 1;
      while (utils::Random::random_int(0, 1))
        pitch -= 1;

      if (pitch < 0)
        sequence.append(std::string(-pitch, Symbol::PITCH_DOWN));
      if (pitch > 0)
        sequence.append(std::string(pitch, Symbol::PITCH_UP));
    
      // Generate a roll rotation sequence of random length.
      roll = 0;
      while (utils::Random::random_int(0, 1))
        roll += 1;
      while (utils::Random::random_int(0, 1))
        roll -= 1;

      if (roll < 0)
        sequence.append(std::string(-roll, Symbol::ROLL_LEFT));
      if (roll > 0)
        sequence.append(std::string(roll, Symbol::ROLL_RIGHT));
    }

    return sequence;
  }

  std::string String::get_random_string() {
    this->string = "";

    while ((int) this->string.size() < this->target_length) {
      // Start with a random rotation sequence?
      if (utils::Random::random_int(0, 1))
        this->string.append(random_rotation_sequence());
      
      this->string.append(random_sequence(this->max_branch_depth));
    }

    return this->string;
  }

  String::String(int target_length, int max_branch_depth) {
    this->target_length    = target_length;
    this->max_branch_depth = max_branch_depth;
  }
}

