"""
gen_grammar.py

Date: 2025-02-05 16:04
Author: Thomas Morton
Email: sc21tam@leeds.ac.uk
ID: 201492718
"""


import os


"""
Load symbols (terminals) from symbols.txt

These act as instructions for the turtle, and are used in the
generation of non-terminals for production rules.
"""
def _load_symbols() -> dict[str, list[str]]:
    script_dir = os.path.dirname(os.path.realpath(__file__))
    file_path = os.path.join(script_dir, "symbols.txt")

    symbols = {}

    with open(file_path, "r") as file:
        for line in file:
            # Skip comment lines.
            if line.strip().startswith("//"):
                continue

            # Skip empty lines.
            if line.strip() == "":
                continue
            
            parts = line.split(":", 1)
            
            # Group symbols into their categories.
            if len(parts) == 2:
                category, chars = parts
                symbols[category.strip()] = list(chars.strip())

        print(symbols)
        return symbols

_load_symbols()


