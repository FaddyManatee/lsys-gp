"""
grammar.py

Date: 2025-02-05 14:04
Author: Thomas Morton
Email: sc21tam@leeds.ac.uk
ID: 201492718
"""


from abc import ABC, abstractmethod


"""
Production (Class)
Represents a production of an L-system grammar.

Fields:
- predecessor: The non-terminal to expand.
- successor:   The result of expanding the non-terminal.
- probability: The probability that this production rule
               will be chosen (for DOL-systems, this is
               implicitly 1.0).
"""
class Production:
    def __init__(self,
                 predecessor: str,
                 successor: str,
                 probability: float = 1.0) -> None:

        self._predecessor = predecessor
        self._successor = successor
        self._probability = probability

    
    def __str__(self):
        if self._probability == 1.0:
            return f"{self._predecessor}=>{self._successor}"
        else:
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
other properties (i.e. branch angles and iterations).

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
    def add_production(self, p: Production) -> bool:
        pass


    @abstractmethod
    def save_to_file(self) -> None:
        pass


"""
DOL (Class)
Represents an L-system that is deterministic and context-free.
"""
class DOL(L_System):
    def __init__(self,
                 depth:         int,
                 angle:         float,
                 length:        float,
                 shrink:        float,
                 axiom:         str,
                 terminals:     list[str],
                 non_terminals: list[str]) -> None:

        super().__init__(depth, angle, length, shrink, axiom, terminals, non_terminals)

    
    """
    Adds a production rule to the grammar.
    
    For DOL-systems:
    - The probability for a production is 1.0.
    - The predecessor of the production is not a predecessor of an existing production.

    Arguments:
    - p: the production rule to add.

    Returns:
    - bool: True if the production was legal and added successfully.
            False otherwise.
    """
    def add_production(self, p: Production) -> bool:
        # The probability for a production in a DOL-system is implicitly 1.0.
        if p.get_probability() != 1.0:
            return False

        # Predecessor must not be a predecessor of an existing production.
        for production in self._productions:
            if p.get_predecessor() == production.get_predecessor():
                return False
        
        self._productions.append(p)
        return True
 

    def save_to_file(self) -> None:
        # n=depth,d=angle,l=length,s=shrink
        # axiom (a non-terminal)
        # p_1 => ...
        # p_2 => ...
        # ...
        # p_n => ...
        pass


"""
Stochastic (Class)
Represents an L-system that is non-deterministic and context-free.
"""
class Stochastic(L_System):
    def __init__(self,
                 depth:         int,
                 angle:         float,
                 length:        float,
                 shrink:        float,
                 axiom:         str,
                 terminals:     list[str],
                 non_terminals: list[str]) -> None:

        super().__init__(depth, angle, length, shrink, axiom, terminals, non_terminals)


    """
    Adds a production rule to the grammar.
    
    For stochastic L-systems:
    - The probabilities for productions with the same predecessor must sum to 1.0.

    Arguments:
    - p: the production rule to add.

    Returns:
    - bool: True if the production was legal and added successfully.
            False otherwise.
    """
    def add_production(self, p: Production) -> bool:
        # Check probability sum constraint.
        sum = p.get_probability()

        for production in self._productions:
            if p.get_predecessor() == production.get_predecessor():
                sum += production.get_probability()

        if sum != 1.0:
            return False

        self._productions.append(p)
        return True


    def save_to_file(self) -> None:
        # n=depth,delta=angle,l=length,s=shrink
        # axiom (a non-terminal)
        # F (p)=> ...
        # F (p)=> ...
        # ...
        pass

