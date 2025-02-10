"""
alphabet.py

Date: 06/02/2025 08:47
Author: Thomas Morton
Email: sc21tam@leeds.ac.uk
ID: 201492718
"""


# NOTE: L-system construction and inference would be a good idea to include
# in the final report.


"""
Constants (or terminals) that encode turtle instructions in 3D space.
Based on: Appendix C - Turtle interpretation of symbols p209 (Book: ABP)
          paulbourke.net/fractals/lsys
"""
class Alphabet:
    # GEOMETRIC.
    YAW_LEFT        = "-"
    YAW_RIGHT       = "+"
    PITCH_UP        = "^"
    PITCH_DOWN      = "&"
    ROLL_LEFT       = "\\"
    ROLL_RIGHT      = "/"
    DECREASE_LENGTH = "<"  # Divide line length by line length scaling factor.
    INCREASE_LENGTH = ">"  # Multiply line length by line length scaling factor.
    DECREASE_ANGLE  = "("  # Decrement turning angle by turning angle decrement.
    INCREASE_ANGLE  = ")"  # Incremenet turning angle by turning angle increment.
    RESET_ANGLE     = "$"

    # BRANCHING.
    START_BRANCH    = "["
    END_BRANCH      = "]"
    CUT_BRANCH      = "%"

    # ORGANS.
    LEAF            = "#"
    FLOWER          = "@"

