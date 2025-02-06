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
    DRAWING = [
        "f"             # Move forward and draw line.
    ]


    """
    Constants (or terminals) that encode turtle movements in 3D space.
    Based on Appendix C - Turtle interpretation of symbols p209 (Book: ABP)
    """
    GEOMETRIC = [
        "+",            # Yaw left.
        "-",            # Yaw right.
        "^",            # Pitch up.
        "&",            # Pitch down.
        "\\",           # Roll left.
        "/"             # Roll right.
        "$",            # Rotate the turtle to vertical.
    ]


    """
    Constants (or terminals) that represent plant organs.
    """
    ORGANS = [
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

    
    # DEFAULTS
    @staticmethod
    def default_constant() -> str:
        return Alphabet.DRAWING[0]


    @staticmethod
    def default_variable() -> str:
        return "F"


    # GEOMETRIC
    @staticmethod
    def yaw_left() -> str:
        return Alphabet.GEOMETRIC[0]


    @staticmethod
    def yaw_right() -> str:
        return Alphabet.GEOMETRIC[1]


    @staticmethod
    def pitch_up() -> str:
        return Alphabet.GEOMETRIC[2]


    @staticmethod
    def pitch_down() -> str:
        return Alphabet.GEOMETRIC[3]


    @staticmethod
    def roll_right() -> str:
        return Alphabet.GEOMETRIC[4]


    @staticmethod
    def roll_left() -> str:
        return Alphabet.GEOMETRIC[5]


    @staticmethod
    def face_vertical() -> str:
        return Alphabet.GEOMETRIC[6]


    # ORGANS
    @staticmethod
    def place_leaf() -> str:
        return Alphabet.ORGANS[0]


    @staticmethod
    def place_flower() -> str:
        return Alphabet.ORGANS[1]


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

