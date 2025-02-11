"""
grammar.py

Date: 05/02/2025 14:04
Author: Thomas Morton
Email: sc21tam@leeds.ac.uk
ID: 201492718
"""


from abc import ABC, abstractmethod
import itertools
import random

from production import Production


"""
L_System (Abstract Class)
Encapsulates the mathematical definition of an L-system and
other properties (i.e. branch angles and length).

Property Fields:
- iterations:   The number of iterations. In each iteration, as many production
                rules as possible are to be applied simultaneously.
- n_rules:      The number of production rules the grammar has.
- branch_depth: How deep branches from the main branch can branch out.
- angle:        The angle at which the turtle will traverse in 3D space, with 
                associated increment.
- length:       Initial branch length and associated scaling factor.
"""
class L_System(ABC):
    def __init__(self,
                 n_rules:       int,
                 iterations:    int,
                 branch_depth:  int,
                 angle:         tuple[float, float],
                 length:        tuple[float, float]) -> None:
    
        # Properties.
        self._non_terminals = [chr(ord("A") + i) for i in range(n_rules)]
        self._iterations = iterations
        self._branch_depth = branch_depth
        self._angle = angle
        self._length = length

        # Create random axiom.
        self._axiom = Production("", self._non_terminals, branch_depth).get_successor()

        # Subclasses populate the list of productions appropriately.
        self._productions = []


    @abstractmethod
    def generate_string(self) -> str:
        pass


    def get_header(self, minimal: bool = False) -> str:
        if minimal:
            return (
                f"a={self._angle}\n"
                f"l={self._length}\n"
            )

        return (
            f"n={self._iterations}\n"
            f"a={self._angle}\n"
            f"l={self._length}\n"
            f"w={self._axiom}\n"
        )


"""
D0L_System (Class)
Represents an L-system that is deterministic and context-free.
"""
class D0L_System(L_System):
    def __init__(self,
                 n_rules:       int,
                 iterations:    int,
                 branch_depth:  int,
                 angle:         tuple[float, float],
                 length:        tuple[float, float]) -> None:

        super().__init__(n_rules, iterations, branch_depth, angle, length)
        self.__create_productions() 


    def __str__(self) -> str:
        return f"{"\n".join(map(str, self._productions))}"


    """
    Creates n random production rules.
    
    For D0L-systems:
    - The probability for a production is 1.0.
    - Predecessors of each production rule are unique.
    """
    def __create_productions(self):
        for i in range(0, len(self._non_terminals)):
            p = Production(self._non_terminals[i],
                           self._non_terminals,
                           self._branch_depth)
            
            self._productions.append(p)


    def generate_string(self) -> str:
        # Start with the axiom.
        string = self._axiom
        
        # Apply the expansion rules for a set number of iterations.
        for _ in range(self._iterations):
            new_string = ""
            
            # Iterate over each character in the current string.
            for char in string:
                # Check if there is a production rule for the current character.
                applied = False
                for production in self._productions:
                    if char == production.get_predecessor():
                        # If the current char matches the predecessor, apply the rule.
                        new_string += production.get_successor()
                        applied = True
                        break
                
                # If no production rule was applied, keep the character as is.
                if not applied:
                    new_string += char

            # After one iteration, update the string to the expanded one.
            string = new_string
        
        return string


"""
S0L_System (Class)
Represents a stochastic L-system (one that is non-deterministic and context-free).
"""
class S0L_System(L_System):
    def __init__(self,
                 n_rules:       int,
                 m_variants:    int,
                 iterations:    int,
                 branch_depth:  int,
                 angle:         tuple[float, float],
                 length:        tuple[float, float]) -> None:

        super().__init__(n_rules, iterations, branch_depth, angle, length)
        self._variants = m_variants
        self.__create_productions()


    def __str__(self) -> str:
        flattened = list(itertools.chain.from_iterable(self._productions))
        return f"{"\n".join(map(str, flattened))}"


    """
    Creates n random production rules with m variants for each.
    
    For S0L-systems:
    - Probability for productions with same predecessor must sum to 1.0.
    """
    def __create_productions(self):
        for i in range(0, len(self._non_terminals)):
            # Generate m random probabilities.
            values = [random.random() for _ in range(self._variants)]
    
            # Normalise the probabilities so that their sum is 1.
            total = sum(values)
            normalised_values = [x / total for x in values]

            variants = []
            for j in range(self._variants):
                p = Production(self._non_terminals[i],
                               self._non_terminals,
                               self._branch_depth,
                               normalised_values[j])
                variants.append(p)

            self._productions.append(variants)


    def generate_string(self) -> str:
        # Start with the axiom.
        string = self._axiom
        
        # Apply the expansion rules for a set number of iterations.
        for _ in range(self._iterations):
            new_string = ""
            
            # Iterate over each character in the current string.
            for char in string:
                # Check if there is a production rule for the current character.
                applied = False
                for productions in self._productions:
                    if char == productions[0].get_predecessor():
                        # If the current char matches the predecessor, apply the rule.

                        # Extract the probability values.
                        weights = [p.get_probability() for p in productions]

                        # Randomly select based on the probabilities.
                        selected = random.choices(productions, weights=weights, k=1)[0]

                        new_string += selected.get_successor()
                        applied = True
                        break
 
                # If no production rule was applied, keep the character as is.
                if not applied:
                    new_string += char

            # After one iteration, update the string to the expanded one.
            string = new_string
        
        return string

