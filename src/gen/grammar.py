"""
grammar.py

Date: 05/02/2025 14:04
Author: Thomas Morton
Email: sc21tam@leeds.ac.uk
ID: 201492718
"""


from abc import ABC, abstractmethod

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
                 predecessor: str   = Alphabet.default_variable(),
                 successor:   str   = Alphabet.default_constant(),
                 probability: float = 1.0) -> None:

        self._predecessor = predecessor
        self._successor   = successor
        self._probability = probability


    @classmethod
    def random_production(cls, probability: float = 1.0):
        # All productions start with a draw command or non-terminal.
        # Rotations follow draw commands, but are optional.
        # Geometric operations cannot be followed by their inverse.
        # Idemopotent geometric operations cannot be adjacent.
        # Organs can only follow an occurrence of f.
        # Only one organ can occurr after an occurrence of f.
        # Once an organ is encountered, no other symbols can occur.
        return cls("", "", probability)


    def __str__(self):
        if self._probability == 1.0:
            return f"{self._predecessor}=>{self._successor}"
        
        return f"{self._predecessor}({self._probability})=>{self._successor}"


    def get_predecessor(self) -> str:
        return self._predecessor


    def get_successor(self) -> str:
        return self._successor


    def get_probability(self) -> float:
        return self._probability


"""
L_System (Abstract Class)
Encapsulates the mathematical definition of an L-system and
other properties (i.e. branch angles and length).

G = (V, w, P)

Grammar Specific Fields:
- axiom (w):
- productions (P):
- terminals:
- non-terminals:


Property Fields:
- depth:  ?
- angle:  The angle at which the turtle will traverse in 3D space.
- length: Initial branch length.
- shrink: A factor between 0 and 1 which controls by how much branch length
          decreases as the turtle draws deeper branches.
"""
class L_System(ABC):
    def __init__(self,
                 depth:         int,
                 angle:         float,
                 length:        float,
                 shrink:        float,
                 axiom:         str,
                 terminals:     list[str],
                 non_terminals: list[str]) -> None:
   
        # Grammar specific fields.
        self._axiom = axiom
        self._terminals = terminals
        self._non_terminals = non_terminals
        self._productions = []
 
        # Other properties.
        self._depth = depth
        self._angle = angle
        self._length = length
        self._shrink = shrink


    @abstractmethod
    def _validate_production(self, production: Production) -> bool:
        pass


    @abstractmethod
    def create_productions(self, n: int):
        pass


    def save_to_file(self, path: str) -> None:
        with open(path, "w") as file:
            file.write(f"n={self._depth},d={self._angle},l={self._length},s={self._shrink}\n")
            file.write(f"{self._axiom}\n")
            
            for p in self._productions:
                file.write(f"{str(p)}\n")


"""
D0L_System (Class)
Represents an L-system that is deterministic and context-free.
"""
class D0L_System(L_System):
    def __init__(self,
                 depth:         int,
                 angle:         float,
                 length:        float,
                 shrink:        float,
                 axiom:         str,
                 terminals:     list[str],
                 non_terminals: list[str]) -> None:

        super().__init__(depth,
                         angle,
                         length,
                         shrink,
                         axiom,
                         terminals,
                         non_terminals)

 
    """
    Checks if a production rule can be added to the grammar.
    
    For D0L-systems:
    - The probability for a production is 1.0.
    - Predecessors of each production rule are unique.

    Arguments:
    - p: the production rule to add.

    Returns:
    - bool: True if the production was legal and added successfully.
            False otherwise.
    """
    def _validate_production(self, production: Production) -> bool:
        # The probability for a production in a DOL-system is implicitly 1.0.
        # if production.get_probability() != 1.0:
            # return False

        # Predecessor must not be a predecessor of other productions.
        for p in self._productions:
            if production.get_predecessor() == p.get_predecessor():
                return False
        
        # self._productions.append(production)
        return True


"""
S0L_System (Class)
Represents a stochastic L-system (one that is non-deterministic and context-free).
"""
class S0L_System(L_System):
    def __init__(self,
                 depth:         int,
                 angle:         float,
                 length:        float,
                 shrink:        float,
                 axiom:         str,
                 terminals:     list[str],
                 non_terminals: list[str]) -> None:

        super().__init__(depth,
                         angle,
                         length,
                         shrink,
                         axiom,
                         terminals,
                         non_terminals)


    """
    Checks if a production rule can be added to the grammar.
    
    For S0L-systems:
    - Probability for productions with same predecessor must sum to 1.0.

    Arguments:
    - p: the production rule to add.

    Returns:
    - bool: True if the production was legal and added successfully.
            False otherwise.
    """
    def _validate_production(self, production: Production) -> bool:
        sum = production.get_probability()

        # Check probability sum constraint.
        for p in self._productions:
            if production.get_predecessor() == p.get_predecessor():
                sum += p.get_probability()

        if sum != 1.0:
            return False

        # self._productions.append(production)
        return True

