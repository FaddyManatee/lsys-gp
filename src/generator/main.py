import os

import grammar


name = "testificate"
g = grammar.S0L_System(iterations=2,
                       n_rules=3,
                       m_variants=2,
                       branch_depth=2,
                       angle=(20, 2),
                       length=(4, 2))

print(g.generate_string())
print()
print(g.generate_string())
print()
print(g)

# Get the absolute path of the directory where the script is located.
script_dir = os.path.dirname(os.path.abspath(__file__))

# Define the top-level directory and subdirectory relative to the script's location.
top_level_directory = os.path.join(script_dir, "../../data")
subdirectory = os.path.join(top_level_directory, name)

os.makedirs(subdirectory, exist_ok=True)

grammar_file = os.path.join(subdirectory, f"{name}.lsys")
string_file = os.path.join(subdirectory, f"{name}.txt")

with open(grammar_file, "w") as file:
    file.write(str(g))

with open(string_file, "w") as file:
    file.write(g.get_header())
    file.write("\n")
    file.write(g.generate_string())


