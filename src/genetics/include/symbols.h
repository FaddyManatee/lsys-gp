/*
 * symbols.h 
 *
 * Date: 10/02/2025 14:53
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef SYMBOLS_H
#define SYMBOLS_H

namespace genetics {
  enum Symbol {
    // GEOMETRIC.
    MOVE_FORWARD    = 'F',
    YAW_LEFT        = '-',
    YAW_RIGHT       = '+',
    PITCH_UP        = '^',
    PITCH_DOWN      = '&',
    ROLL_LEFT       = '\\',
    ROLL_RIGHT      = '/',
    DECREASE_ANGLE  = '<',
    INCREASE_ANGLE  = '>',
    RESET_ANGLE     = '$',

    // BRANCHING.
    BRANCH_START    = '[',
    BRANCH_END      = ']',

    // META SYMBOLS.
    DEFAULT         = 'd',
    CROSSOVER       = 'c',
    MUTATION        = 'm'
  };
}

#endif  // SYMBOLS_H

