import argparse
import os

import grammar


def __write_string(grammar: grammar.L_System, name: str, path: str):
    type_name = type(grammar).__name__[:3]

    # Get the absolute path of the directory where this script is located.
    script_dir = os.path.dirname(os.path.abspath(__file__))
    
    # Define the top-level directory and subdirectories relative to the scripts location.
    dir = os.path.join(script_dir, path)
    subdir_strings  = os.path.join(dir, f"{type_name}/strings")
    os.makedirs(subdir_strings, exist_ok=True)

    string_file = os.path.join(subdir_strings, f"{name}.txt")

    with open(string_file, "w") as file:
        file.write(grammar.get_header(minimal=True))
        file.write("\n")
        file.write(grammar.generate_string())


def __write_grammar(grammar: grammar.L_System, name: str, path: str):
    type_name = type(grammar).__name__[:3]

    # Get the absolute path of the directory where this script is located.
    script_dir = os.path.dirname(os.path.abspath(__file__))
    
    # Define the top-level directory and subdirectories relative to the scripts location.
    dir = os.path.join(script_dir, path)
    subdir_grammars = os.path.join(dir, f"{type_name}/grammars")
    os.makedirs(subdir_grammars, exist_ok=True)

    grammar_file = os.path.join(subdir_grammars, f"{name}.lsys")

    with open(grammar_file, "w") as file:
        file.write(grammar.get_header(minimal=False))
        file.write("\n")
        file.write(str(grammar))


def __generate_S0L(n_grammars: int, n_strings: int, path: str):
    for _ in range(n_grammars):
        # TODO: Replace placeholder values with random ones.
        g = grammar.S0L_System(n_rules=2,
                               m_variants=3, 
                               iterations=2, 
                               branch_depth=6, 
                               angle=(0, 0), 
                               length=(0, 0))

        __write_grammar(g, "Testificate", path)

        for i in range(n_strings):
            __write_string(g, f"Testificate{i:02}", path)


def __generate_D0L(n_grammars: int, path: str):
    for _ in range(n_grammars):
        # TODO: Replace placeholder values with random ones.
        g = grammar.D0L_System(n_rules=2,
                               iterations=2, 
                               branch_depth=6,
                               angle=(0, 0),
                               length=(0, 0))

        __write_grammar(g, "Testificate", path)
        __write_string(g, "Testificate", path)


def __parse_args():
    parser = argparse.ArgumentParser(description="Generate L-system grammars and strings")

    # Number of examples to generate.
    parser.add_argument("n_grammars", type=int,
                        help="The number of grammars to generate")
    # Type of L-system.
    parser.add_argument("ls_type", choices=["D0L", "S0L"],
                        help="The type of L-system to generate (either 'D0L' or 'S0L')")
    # File path to save generated data.
    parser.add_argument("file_path", type=str,
                        help="Path to the directory where generated data will be saved")
    # S0L-specific arguments.
    parser.add_argument("--n_strings", type=int,
                        help="The number of strings to generate from each grammar (S0L only)")

    return parser.parse_args()


def main():
    args = __parse_args()

    # Check if S0L is selected and n_strings is provided.
    if args.ls_type == "S0L" and args.n_strings is None:
        print("Error: n_strings is required for S0L-systems")
        return
    elif args.ls_type == "S0L":
        __generate_S0L(args.n_grammars, args.n_strings, args.file_path)

    elif args.ls_type == "D0L":
        __generate_D0L(args.n_grammars, args.file_path)
    

if __name__ == "__main__":
    main()

