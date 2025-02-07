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
    def __random_rotation_sequence(cls):
        rotation = ""
    
        yaw = 0
        while random.choice([0, 1]):
            yaw += 1
        while random.choice([0, 1]):
            yaw -= 1
        if yaw < 0:
            rotation += Alphabet.yaw_left() * -yaw
        elif yaw > 0:
            rotation += Alphabet.yaw_right() * yaw
    
        pitch = 0
        while random.choice([0, 1]):
            pitch += 1
        while random.choice([0, 1]):
            pitch -= 1
        if pitch < 0:
            rotation += Alphabet.pitch_down() * -pitch
        elif pitch > 0:
            rotation += Alphabet.pitch_up() * pitch

        roll = 0
        while random.choice([0, 1]):
            roll += 1
        while random.choice([0, 1]):
            roll -= 1
        if roll < 0:
            rotation += Alphabet.roll_left() * -roll
        elif roll > 0:
            rotation += Alphabet.roll_right() * roll

        return rotation


    @classmethod
    def __random_branch(cls, non_terminals: list[str], depth: int):
        if depth == 0:
            return ""

        branch = Alphabet.start_branch()

        while True:
            # Start with a non-terminal.
            branch += random.choice(non_terminals)
    
            # Optional rotation sequence.
            rotation = Production.__random_rotation_sequence()
            
            # Branch or non-terminal.
            b = ""
            variable = ""
            
            match random.choice([0, 1]):
                case 0:
                    variable = random.choice(non_terminals)
                case 1:
                    b += Production.__random_branch(non_terminals, depth - 1)
            
            if len(rotation) > 0:
                branch += rotation
                branch += variable
                branch += b

            # Continue with this production?
            if random.choice([0, 1]):
                break
    
        branch += Alphabet.end_branch()
        return branch


    """
    Create a leaf production rule.
    """
    @classmethod
    def leaf_production(cls):
        cls(Alphabet.leaf_variable(), Alphabet.place_leaf())

    """
    Create a flower production rule.
    """
    @classmethod
    def flower_production(cls):
        cls(Alphabet.flower_variable(), Alphabet.place_flower())


    """
    Create a random production rule given a predecessor and list of non-terminals.
    Based on Barsley Fern.
    """
    @classmethod
    def random_production(cls, 
                          predecessor: str,
                          non_terminals: list[str],
                          probability: float = 1.0,
                          branch_depth: int = 2):

        successor = ""
        while True:
            # Start with a non-terminal.
            successor += random.choice(non_terminals)
        
            # Optional rotation sequence.
            rotation = Production.__random_rotation_sequence()
            
            # Branch or non-terminal.
            branch = ""
            variable = ""
            
            match random.choice([0, 1]):
                case 0:
                    variable = random.choice(non_terminals)
                case 1:
                    branch += Production.__random_branch(non_terminals, branch_depth)
            
            if len(rotation) > 0:
                successor += rotation
                successor += variable
                successor += branch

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

