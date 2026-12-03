"""Junta as 4 peças da caixa v5 numa mesa só (GTMax3D A3v2, área de 300 x 200 mm).
Espaço de 15 mm entre as peças, para caber o brim de 5 a 8 mm de cada uma."""
import os, numpy as np, trimesh
AQUI = os.path.dirname(os.path.abspath(__file__))
IMP = os.path.join(AQUI, "..", "imprimir")
VAO = 15.0
pecas = [trimesh.load(os.path.join(IMP, f"caixa_alerta_{k}_v5.stl")) for k in ("corpo", "tampa", "painel", "disco")]
x, out = 0.0, []
for i, t in enumerate(pecas):
    t = t.copy(); t.apply_translation(-t.bounds[0])
    if i == 3:   # o disco fica embaixo do painel
        t.apply_translation([x_painel, pecas[2].extents[1] + VAO, 0])
    else:
        if i == 2: x_painel = x
        t.apply_translation([x, 0, 0]); x += t.extents[0] + VAO
    out.append(t)
m = trimesh.util.concatenate(out)
m.apply_translation(-m.bounds[0])
m.export(os.path.join(IMP, "caixa_alerta_mesa_completa_v5.stl"))
print("medidas da mesa:", np.round(m.extents, 1))
