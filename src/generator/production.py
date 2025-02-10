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
Represents a production rule of an L-system grammar.

Fields:
- predecessor: The non-terminal to expand.
- successor:   The result of expanding the non-terminal.
- probability: The probability that this production rule
               will be chosen (for D0L-systems, this is
               implicitly 1.0).
"""
class Production:
    def __init__(self,
                 predecessor:   str,
                 non_terminals: list[str],
                 branch_depth:  int,
                 probability:   float = 1.0) -> None:

        successor = ""
        while True:
            # Start with a random rotation sequence?
            if random.choice([0, 1]):
                successor += Production.__random_rotation_sequence()

            successor += Production.__random_sequence(non_terminals, branch_depth)
            
            # Continue with this production?
            if random.choice([0, 1]):
                break

        self._predecessor = predecessor
        self._successor = successor
        self._probability = probability


    @staticmethod
    def __random_sequence(non_terminals: list[str], depth: int) -> str:        
        successor_part = ""

        # Start with a non-terminal.
        successor_part += random.choice(non_terminals)

        # Branch or non-terminal.
        if random.choice([0, 1]):        
            # Rotate, reset, or neither?
            match random.choice([0, 1, 2]):
                case 1:
                    successor_part += Production.__random_rotation_sequence()
                case 2:
                    successor_part += Alphabet.RESET_ANGLE
            successor_part += random.choice(non_terminals)
        else:
            successor_part += Production.__random_branch(non_terminals, depth)

        return successor_part


    @staticmethod
    def __random_branch(non_terminals: list[str], depth: int) -> str:
        if depth == 0:
            return ""

        branch = Alphabet.START_BRANCH
        branch += Production.__random_rotation_sequence()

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
            
            # Continue with this branch?
            if random.choice([0, 1]):
                break

            # Reset angle?
            if random.choice([0, 1]):
                branch += Alphabet.RESET_ANGLE
    
        branch += Alphabet.END_BRANCH
        return branch


    @staticmethod
    def __random_rotation_sequence():
        rotation = ""
   
        while len(rotation) == 0:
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


    def __str__(self):
        if self._probability == 1.0:
            return f"{self._predecessor}==>{self._successor}"
        
        return f"{self._predecessor}=({self._probability})=>{self._successor}"


    def get_predecessor(self) -> str:
        return self._predecessor


    def get_successor(self) -> str:
        return self._successor


    def get_probability(self) -> float:
        return self._probability

