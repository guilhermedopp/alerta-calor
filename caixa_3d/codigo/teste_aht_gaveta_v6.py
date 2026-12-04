"""Peça de teste rápida do encaixe do AHT20 em gaveta (caixa v6): um pedaço da câmara do sensor
com o piso, a divisória, a frente e os dois trilhos. Imprima como a caixa: com a frente na mesa."""
import os, runpy, io, contextlib, numpy as np, trimesh
AQUI = os.path.dirname(os.path.abspath(__file__))
with contextlib.redirect_stdout(io.StringIO()):
    g = runpy.run_path(os.path.join(AQUI, "caixa_v6.py"), run_name="lib")
box, body = g["box"], g["body"]
peca = body ^ box(25, 0, 0, 45, 27, g["PART_Z"] + g["PART_T"])
mm = peca.to_mesh()
t = trimesh.Trimesh(np.array(mm.vert_properties)[:, :3], np.array(mm.tri_verts))
t.apply_transform(trimesh.transformations.rotation_matrix(np.pi / 2, [1, 0, 0]))   # frente na mesa
t.apply_translation(-t.bounds[0])
t.export(os.path.join(AQUI, "..", "imprimir", "teste_aht_gaveta_v6.stl"))
print("fechado:", t.is_watertight, "medidas:", np.round(t.extents, 1))
