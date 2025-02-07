"""
production.py

Date: 06/02/2025 19:33
Author: Thomas Morton
Email: sc21tam@leeds.ac.uk
ID: 201492718
"""


import random

from alphabet import Alphabet


"""
Production (Class)
Represents a production of an L-system grammar.

Fields:
- predecessor: The non-terminal to expand.
- successor:   The result of expanding the non-terminal.
- probability: The probability that this production rule
               will be chosen (for D0L-systems, this is
               implicitly 1.0).
"""
class Production:
    def __init__(self,
                 predecessor: str,
                 successor:   str,
                 probability: float = 1.0) -> None:

        self._predecessor = predecessor
        self._successor   = successor
        self._probability = probability


    @classmethod
    def leaf_production(cls, predecessor: str, probability: float = 1.0):
        """Creates a "leaf branch" production rule with a given predecessor."""
        successor = __organ_branch(Alphabet.LEAF)
        cls(predecessor, successor, probability)


    @classmethod
    def flower_production(cls, predecessor: str, probability: float = 1.0):
        """Creates a "flower branch" production rule with a given predecessor."""
        successor = __organ_branch(Alphabet.FLOWER)
        cls(predecessor, successor, probability)


    @classmethod
    def __random_rotation_sequence(cls):
        rotation = ""
    
        yaw = 0
        while random.choice([0, 1]):
            yaw += 1
        while random.choice([0, 1]):
            yaw -= 1
        if yaw < 0:
            rotation += Alphabet.YAW_LEFT * -yaw
        elif yaw > 0:
            rotation += Alphabet.YAW_RIGHT * yaw
    
        pitch = 0
        while random.choice([0, 1]):
            pitch += 1
        while random.choice([0, 1]):
            pitch -= 1
        if pitch < 0:
            rotation += Alphabet.PITCH_DOWN * -pitch
        elif pitch > 0:
            rotation += Alphabet.PITCH_UP * pitch

        roll = 0
        while random.choice([0, 1]):
            roll += 1
        while random.choice([0, 1]):
            roll -= 1
        if roll < 0:
            rotation += Alphabet.ROLL_LEFT * -roll
        elif roll > 0:
            rotation += Alphabet.ROLL_RIGHT * roll

        return rotation


    @staticmethod
    def __random_sequence(non_terminals: list[str], depth: int):
        successor_part = ""

        # Start with a non-terminal.
        successor_part += random.choice(non_terminals)

        # Optional rotation sequence.
        rotation = Production.__random_rotation_sequence()
        if len(rotation) > 0:
            successor_part += rotation

        # Branch or non-terminal.
        b = ""
        v = ""
        match random.choice([0, 1]):
            case 0:
                v = random.choice(non_terminals)
            case 1:
                b += Production.__random_branch(non_terminals, depth)

        # Add the non-terminal and branch if applicable
        successor_part += v + b
        return successor_part


    @classmethod
    def __random_branch(cls, non_terminals: list[str], depth: int):
        if depth == 0:
            return ""

        branch = Alphabet.START_BRANCH

        # Angle: decrease, increase, or keep the same?
        match random.choice([0, 1, 2]):
            case 1:
                branch += Alphabet.DECREASE_ANGLE
            case 2:
                branch += Alphabet.INCREASE_ANGLE

        # Length: decrease, increase, or keep the same?
        match random.choice([0, 1, 2]):
            case 1:
                branch += Alphabet.DECREASE_LENGTH
            case 2:
                branch += Alphabet.INCREASE_LENGTH

        while True:
            branch += Production.__random_sequence(non_terminals, depth - 1)
            
            # Continue with this production?
            if random.choice([0, 1]):
                break
    
        branch += Alphabet.END_BRANCH
        return branch


    @classmethod
    def random_production(cls,
                          predecessor: str,
                          non_terminals: list[str],
                          probability: float = 1.0,
                          branch_depth: int = 2):
        successor = ""
        while True:
            successor += Production.__random_sequence(non_terminals, branch_depth)
            # Continue with this production?
            if random.choice([0, 1]):
                break

        return cls(predecessor, successor, probability)


    def __str__(self):
        if self._probability == 1.0:
            return f"{self._predecessor}=>{self._successor}"
        
        return f"{self._predecessor}={self._probability}>{self._successor}"


    def get_predecessor(self) -> str:
        return self._predecessor


    def get_successor(self) -> str:
        return self._successor


    def get_probability(self) -> float:
        return self._probability

