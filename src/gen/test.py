import grammar


g = grammar.D0L_System(3, 2, 2, (20, 2), (4, 2))
print(g)
print()
print(g.generate_string())

