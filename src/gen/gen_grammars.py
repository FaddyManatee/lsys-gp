"""
gen_grammar.py

Date: 2025-02-05 16:04
Author: Thomas Morton
Email: sc21tam@leeds.ac.uk
ID: 201492718
"""


import json
import os


"""
Comments are illegal in JSON. This function removes comments from
symbols.json before attempting to parse it.
"""
def _remove_comments(text: str) -> str:
    lines = text.splitlines()
    cleaned_lines = []

    for line in lines:
        # If present, remove "//" and any characters that follow.
        if "//" in line:
            line = line.split("//")[0].strip()
        cleaned_lines.append(line)

    return "\n".join(cleaned_lines)


"""
Load symbols/terminals from symbols.json

These act as instructions for the turtle, and are used in the
generation of non-terminals for production rules.
"""
def _load_symbols() -> list[list[str]]:
    script_dir = os.path.dirname(os.path.realpath(__file__))
    file_path = os.path.join(script_dir, "symbols.json")

    with open(file_path, "r") as file:
        raw_json = _remove_comments(file.read())
        data = json.loads(raw_json)

        return data



