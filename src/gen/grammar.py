"""
grammar.py

Date: 05/02/2025 14:04
Author: Thomas Morton
Email: sc21tam@leeds.ac.uk
ID: 201492718
"""


from abc import ABC, abstractmethod

from production import Production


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
- depth:  The number of iterations. In each iteration, as many production
          rules as possible are applied simultaneously.
- angle:  The angle at which the turtle will traverse in 3D space.
- length: Initial branch length.
- scale:  A factor between 0 and 1 which controls by how much branch length
          decreases as the turtle draws deeper branches.
"""
class L_System(ABC):
    def __init__(self,
                 depth:         int,
                 angle:         float,
                 length:        float,
                 scale:         float,
                 axiom:         str,
                 terminals:     list[str],
                 non_terminals: list[str]) -> None:
   
        # Grammar specific fields.
        self._axiom = axiom
        self._terminals = terminals
        self._non_terminals = non_terminals
        self._productions = []

        # For the investigation, all L-systems must have the following two rules:
        self._productions.append(Production.leaf_production())
        self._productions.append(Production.flower_production())
 
        # Other properties.
        self._depth = depth
        self._angle = angle
        self._length = length
        self._scale = scale


    @abstractmethod
    def __validate_production(self, production: Production) -> bool:
        pass


    @abstractmethod
    def create_productions(self, n: int):
        pass


    def save_to_file(self, path: str) -> None:
        with open(path, "w") as file:
            file.write(f"n={self._depth},d={self._angle},l={self._length},s={self._scale}\n")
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
                 scale:         float,
                 axiom:         str,
                 terminals:     list[str],
                 non_terminals: list[str]) -> None:

        super().__init__(depth,
                         angle,
                         length,
                         scale,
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
    def __validate_production(self, production: Production) -> bool:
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
                 scale:         float,
                 axiom:         str,
                 terminals:     list[str],
                 non_terminals: list[str]) -> None:

        super().__init__(depth,
                         angle,
                         length,
                         scale,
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
    def __validate_production(self, production: Production) -> bool:
        sum = production.get_probability()

        # Check probability sum constraint.
        for p in self._productions:
            if production.get_predecessor() == p.get_predecessor():
                sum += p.get_probability()

        if sum != 1.0:
            return False

        # self._productions.append(production)
        return True

