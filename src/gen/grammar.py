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

Property Fields:
- iterations: The number of iterations. In each iteration, as many production
              rules as possible are applied simultaneously.
- angle:      The angle at which the turtle will traverse in 3D space, with 
              associated increment.
- length:     Initial branch length and associated scaling factor.
"""
class L_System(ABC):
    def __init__(self,
                 iterations:    int,
                 angle:         tuple[float, float],
                 length:        tuple[float, float],
                 terminals:     list[str],
                 non_terminals: list[str],
                 axiom:         str) -> None:
   
        # Grammar specific fields.
        self._terminals = terminals
        self._non_terminals = non_terminals
        self._axiom = axiom
        self._productions = []
 
        # Other properties.
        self._iterations = iterations 
        self._angle = angle
        self._length = length


    @abstractmethod
    def __validate_production(self, production: Production) -> bool:
        pass


    @abstractmethod
    def create_productions(self, n: int):
        pass


    def save_to_file(self, path: str) -> None:
        with open(path, "w") as file:
            file.write(f"@i={self._iterations}\n")
            file.write(f"@a={self._angle[0]},{self._angle[1]}\n")
            file.write(f"@l={self._length[0]},{self._length[1]}\n")
            file.write(f"@s={self._axiom}\n\n")
            
            for p in self._productions:
                file.write(f"{str(p)}\n")


"""
D0L_System (Class)
Represents an L-system that is deterministic and context-free.
"""
class D0L_System(L_System):
    def __init__(self,
                 iterations:    int,
                 angle:         tuple[float, float],
                 length:        tuple[float, float],
                 terminals:     list[str],
                 non_terminals: list[str],
                 axiom:         str) -> None:

        super().__init__(iterations,
                         angle,
                         length,
                         terminals,
                         non_terminals,
                         axiom)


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
                 iterations:    int,
                 angle:         tuple[float, float],
                 length:        tuple[float, float],
                 terminals:     list[str],
                 non_terminals: list[str],
                 axiom:         str) -> None:

        super().__init__(iterations,
                         angle,
                         length,
                         terminals,
                         non_terminals,
                         axiom)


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

