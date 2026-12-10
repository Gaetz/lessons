"""
Images de rendu du bloc 2 (étapes 1A, 1B, 1C, 1D, 1F) : chaque fonction
refait ce que dessine le draw() de l'étape, avec le moteur partagé rendu.py.

    python generer_bloc2.py        (depuis public/ressources/img)

Instant représentatif, le même pour toutes les étapes : la souris immobile
en (333, 342), bouton relâché. Les ofMap du code donnent alors
angleY ≈ -30° et angleX ≈ +25° : on voit l'avant (bleu), la droite (vert)
et le dessus (orange), comme sur les schémas.

Ce que le moteur logiciel ne fait pas comme le GPU :
- pas de Z-buffer pixel par pixel. Le seul objet qui peut en cacher un autre
  est le cube : une face est visible si elle est tournée vers la caméra
  (le cube est convexe), et un segment (axe, arête) est découpé en petits
  morceaux dont on teste s'ils sont derrière ou dans le cube ;
- 1D : ofLight (pipeline fixe, calcul par sommet) est APPROCHÉ par
  rendu.lambert, une couleur par face (ambiante 0.2 + diffus n·l). Les teintes
  sont proches, pas identiques à la capture du vrai programme.
"""
import numpy as np

from rendu import (Canvas, look_at, perspective, rotate, radians,
                   SOMMETS_CUBE, ARETES_CUBE, FACES_CUBE, NORMALES_CUBE,
                   COULEURS_FACES, lambert)

LARGEUR, HAUTEUR = 800, 600
SOURIS = (333, 342)          # instant choisi (voir en-tête)
OEIL = (0, 0, 6)             # camera.setPosition(0, 0, 6)
LUMIERE = np.array([4.0, 6.0, 8.0])   # lumiere.setPosition(4, 6, 8), 1D

BLANC = (255, 255, 255)
AXES = [((3, 0, 0), (255, 0, 0)), ((0, 3, 0), (0, 255, 0)), ((0, 0, 3), (0, 0, 255))]


def of_map(v, a, b, c, d):
    return c + (v - a) / (b - a) * (d - c)


def matrices():
    """camera.setFov(45) / setNearClip(0.1f) / setFarClip(50.0f) /
    setPosition(0, 0, 6) / lookAt(0, 0, 0)  ==  glm::perspective + glm::lookAt
    (c'est exactement ce que 1F écrit à la main). Puis les deux ofRotateDeg."""
    angle_y = of_map(SOURIS[0], 0, LARGEUR, -180, 180)
    angle_x = of_map(SOURIS[1], 0, HAUTEUR, -180, 180)
    m = np.eye(4)
    m = rotate(m, radians(angle_y), (0, 1, 0))   # ofRotateDeg(angleY, 0, 1, 0)
    m = rotate(m, radians(angle_x), (1, 0, 0))   # ofRotateDeg(angleX, 1, 0, 0)
    v = look_at(OEIL, (0, 0, 0), (0, 1, 0))
    p = perspective(45, LARGEUR / HAUTEUR, 0.1, 50)
    return m, v, p


def cache_par_le_cube(p, oeil_objet):
    """Le point p (repère objet) est-il dans le cube [-1, 1]^3, ou derrière
    lui vu depuis la caméra ? Test du segment œil -> p contre la boîte."""
    p = np.asarray(p, dtype=float)
    if np.all(np.abs(p) < 1.0):
        return True
    d = p - oeil_objet
    t0, t1 = 0.0, 1.0 - 1e-6
    for k in range(3):
        if abs(d[k]) < 1e-12:
            if abs(oeil_objet[k]) > 1.0:
                return False
            continue
        ta = (-1.0 - oeil_objet[k]) / d[k]
        tb = (1.0 - oeil_objet[k]) / d[k]
        if ta > tb:
            ta, tb = tb, ta
        t0, t1 = max(t0, ta), min(t1, tb)
        if t0 > t1:
            return False
    return True


def segment_3d(c, mvp, a, b, couleur, largeur, oeil_objet=None, n=240):
    """Un segment 3D (repère objet). Sans oeil_objet : rien ne le cache
    (étapes sans faces). Sinon, seuls les morceaux visibles sont tracés."""
    a, b = np.asarray(a, dtype=float), np.asarray(b, dtype=float)
    if oeil_objet is None:
        c.line(c.project(mvp, a)[:2], c.project(mvp, b)[:2], couleur, largeur)
        return
    debut = None
    for i in range(n + 1):
        visible = i < n and not cache_par_le_cube(a + (b - a) * (i + 0.5) / n, oeil_objet)
        if visible and debut is None:
            debut = i
        elif not visible and debut is not None:
            pa = a + (b - a) * debut / n
            pb = a + (b - a) * i / n
            c.line(c.project(mvp, pa)[:2], c.project(mvp, pb)[:2], couleur, largeur)
            debut = None


def dessiner_axes(c, mvp, largeur, oeil_objet=None):
    """dessinerAxes(3.0f) de 1A-1D (ofSetLineWidth(2)), ou le mesh axes de 1F."""
    for bout, couleur in AXES:
        segment_3d(c, mvp, (0, 0, 0), bout, couleur, largeur, oeil_objet)


def dessiner_aretes(c, mvp, largeur, oeil_objet=None, echelle=1.0):
    """aretes.draw() ; en 1C-1F sous ofScale(1.002f) contre le z-fighting."""
    pts = [np.array(s, dtype=float) * echelle for s in SOMMETS_CUBE]
    for i, j in ARETES_CUBE:
        segment_3d(c, mvp, pts[i], pts[j], couleur=BLANC, largeur=largeur,
                   oeil_objet=oeil_objet)


def dessiner_faces(c, m, v, p, couleurs):
    liste = [([SOMMETS_CUBE[k] for k in FACES_CUBE[f]], couleurs[f]) for f in range(6)]
    c.faces(p @ v @ m, v @ m, liste)


def oeil_dans_objet(m):
    return (np.linalg.inv(m) @ np.array([*OEIL, 1.0]))[:3]


# ------------------------------------------------------------------ étapes

def etape_1a():
    """draw() de 1A : les trois axes, rien d'autre."""
    m, v, p = matrices()
    c = Canvas()                        # ofBackground(26, 26, 31)
    dessiner_axes(c, p @ v @ m, 2)
    c.save("1a-fenetre.png")


def etape_1b():
    """draw() de 1B : axes puis arêtes blanches (ofSetColor(255),
    ofSetLineWidth(2)). Pas de faces : rien n'est caché."""
    m, v, p = matrices()
    c = Canvas()
    mvp = p @ v @ m
    dessiner_axes(c, mvp, 2)
    dessiner_aretes(c, mvp, 2)
    c.save("1b-aretes.png")


def etape_1c():
    """draw() de 1C : axes, faces aux couleurs de COULEURS_FACES, arêtes
    agrandies de 0.2 %. Les faces cachent l'intérieur des axes."""
    m, v, p = matrices()
    c = Canvas()
    mvp, oeil = p @ v @ m, oeil_dans_objet(m)
    dessiner_faces(c, m, v, p, COULEURS_FACES)
    dessiner_aretes(c, mvp, 2, oeil, echelle=1.002)
    dessiner_axes(c, mvp, 2, oeil)
    c.save("1c-faces.png")


def etape_1d():
    """draw() de 1D, bouton relâché (rotation à la souris, pas angleAuto) :
    faces éclairées, puis axes et arêtes sans éclairage.
    Éclairage APPROCHÉ par lambert (voir en-tête) : la lumière ponctuelle
    est fixe dans le monde en (4, 6, 8), la normale tourne avec le cube."""
    m, v, p = matrices()
    c = Canvas()
    mvp, oeil = p @ v @ m, oeil_dans_objet(m)
    couleurs = []
    for f in range(6):
        centre = (m @ np.array([*np.mean([SOMMETS_CUBE[k] for k in FACES_CUBE[f]], axis=0), 1.0]))[:3]
        normale = m[:3, :3] @ np.array(NORMALES_CUBE[f], dtype=float)
        couleurs.append(lambert(COULEURS_FACES[f], normale, LUMIERE - centre, ambiante=0.2))
    dessiner_faces(c, m, v, p, couleurs)
    dessiner_aretes(c, mvp, 2, oeil, echelle=1.002)
    dessiner_axes(c, mvp, 2, oeil)
    c.save("1d-eclairage.png")


def etape_1f():
    """draw() de 1F, bouton relâché : mêmes matrices calculées avec glm,
    couleurs de 1C sans lumière, lignes de 1 pixel (OpenGL 3.3, pas de
    ofSetLineWidth), puis le texte d'aide en (20, 30), ofSetColor(200)."""
    m, v, p = matrices()
    c = Canvas()
    mvp, oeil = p @ v @ m, oeil_dans_objet(m)
    dessiner_faces(c, m, v, p, COULEURS_FACES)
    dessiner_aretes(c, mvp, 1, oeil, echelle=1.002)   # modelAretes = scale(model, 1.002)
    dessiner_axes(c, mvp, 1, oeil)
    c.text(20, 30, "gl_Position = projection * view * model * position", (200, 200, 200))
    c.save("1f-shader.png")


if __name__ == "__main__":
    etape_1a()
    etape_1b()
    etape_1c()
    etape_1d()
    etape_1f()
