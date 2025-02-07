"""
alphabet.py

Date: 06/02/2025 08:47
Author: Thomas Morton
Email: sc21tam@leeds.ac.uk
ID: 201492718
"""


# NOTE: L-system construction and inference would be a good idea to include
# in the final report.


class Alphabet:
    """
    Required variables (or non-terminals) that all grammars should have.
    """
    REQUIRED = {
        "leaf":   "L",
        "flower": "F"
    }


    """
    Constants (or terminals) that encode turtle rotation in 3D space.
    Based on Appendix C - Turtle interpretation of symbols p209 (Book: ABP)
    """
    ROTATION = [
        "+",            # Yaw left.
        "-",            # Yaw right.
        "^",            # Pitch up.
        "&",            # Pitch down.
        "\\",           # Roll left.
        "/"             # Roll right.
    ]


    """
    Constants (or terminals) that represent plant organs.
    """
    ORGAN = [
        "#",            # Place leaf.
        "@",            # Place flower.
    ]


    """
    Metasymbols for branching.
    """
    BRANCHING = [
        "[",    # Start a branch.
        "]",    # End a branch.
        "%"     # Cut off the remainder of a branch.
    ]


    # REQUIRED
    @staticmethod
    def leaf_variable() -> str:
        return Alphabet.REQUIRED["leaf"]


    @staticmethod
    def flower_variable() -> str:
        return Alphabet.REQUIRED["flower"]


    # ORIENTATION
    @staticmethod
    def yaw_left() -> str:
        return Alphabet.ROTATION[0]


    @staticmethod
    def yaw_right() -> str:
        return Alphabet.ROTATION[1]


    @staticmethod
    def pitch_up() -> str:
        return Alphabet.ROTATION[2]


    @staticmethod
    def pitch_down() -> str:
        return Alphabet.ROTATION[3]


    @staticmethod
    def roll_right() -> str:
        return Alphabet.ROTATION[4]


    @staticmethod
    def roll_left() -> str:
        return Alphabet.ROTATION[5]


    @staticmethod
    def face_vertical() -> str:
        return Alphabet.ROTATION[6]


    # ORGANS
    @staticmethod
    def place_leaf() -> str:
        return Alphabet.ORGAN[0]


    @staticmethod
    def place_flower() -> str:
        return Alphabet.ORGAN[1]


    # BRANCHING
    @staticmethod
    def start_branch() -> str:
        return Alphabet.BRANCHING[0]


    @staticmethod
    def end_branch() -> str:
        return Alphabet.BRANCHING[1]


    @staticmethod
    def cut_branch() -> str:
        return Alphabet.BRANCHING[2]

