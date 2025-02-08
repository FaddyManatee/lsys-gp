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
- iterations:  The number of iterations. In each iteration, as many production
               rules as possible are to be applied simultaneously.
- n_rules:     The number of production rules the grammar has.
- angle:       The angle at which the turtle will traverse in 3D space, with 
               associated increment.
- length:      Initial branch length and associated scaling factor.
"""
class L_System(ABC):
    def __init__(self,
                 iterations:    int,
                 n_rules:       int,
                 angle:         tuple[float, float],
                 length:        tuple[float, float]) -> None:
    
        # Properties.
        self._iterations = iterations
        self._n_rules = n_rules
        self._angle = angle
        self._length = length

        # Create random axiom.
        self._axiom = None

        # Create random productions.
        self._productions = []
        self.__create_productions()


    @abstractmethod
    def __create_productions(self):
        pass


    def save_to_file(self, path: str) -> None:
        with open(path, "w") as file:
            file.write(f"@i={self._iterations}\n")
            file.write(f"@a={self._angle[0]},{self._angle[1]}\n")
            file.write(f"@l={self._length[0]},{self._length[1]}\n")
            file.write(f"@w={self._axiom}\n\n")
            
            for p in self._productions:
                file.write(f"{str(p)}\n")


"""
D0L_System (Class)
Represents an L-system that is deterministic and context-free.
"""
class D0L_System(L_System):
    def __init__(self,
                 iterations:    int,
                 n_rules:       int,
                 angle:         tuple[float, float],
                 length:        tuple[float, float]) -> None:

        super().__init__(iterations, n_rules, angle, length)


    """
    Creates n random production rules.
    
    For D0L-systems:
    - The probability for a production is 1.0.
    - Predecessors of each production rule are unique.
    """
    def __create_productions(self):
        pass

"""
S0L_System (Class)
Represents a stochastic L-system (one that is non-deterministic and context-free).
"""
class S0L_System(L_System):
    def __init__(self,
                 iterations:    int,
                 n_rules:       int,
                 angle:         tuple[float, float],
                 length:        tuple[float, float]) -> None:

        super().__init__(iterations, n_rules, angle, length)


    """
    Creates n random production rules with at most m variants for each.
    
    For S0L-systems:
    - Probability for productions with same predecessor must sum to 1.0.
    """
    def __create_productions(self):
        pass
