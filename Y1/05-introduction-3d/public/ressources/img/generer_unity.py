"""
Images du bloc 4 (Unity) : l'horloge, reconstituée avec rendu.py.

Dimensions exactes du tutoriel (Catlike Coding, « Game Objects and Scripts ») :
cadran = Cylinder échelle (10, 0.2, 10) tourné de 90° en X, heures = Cube
(0.5, 1, 0.1) à 4 unités du centre, aiguilles sur des pivots.

Unity est en repère MAIN GAUCHE (Z vers le fond) ; rendu.py suit OpenGL
(main droite, Z vers nous). Conversion : (x, y, z)_Unity -> (x, y, -z).
Les angles autour de Z gardent le même sens vu par la caméra.

Approximations assumées : éclairage diffus simple (lambert) pour la Directional
Light par défaut, ciel en dégradé à la place de la skybox, pas d'ombres.
Une capture d'écran de Unity peut remplacer chaque image, à nom constant.
"""
from rendu import *

GW, GH = 800, 450  # fenêtre Game en 16:9

GRIS_CADRAN = (225, 225, 225)  # matériau par défaut, à peu près
HEURES = (0x49, 0x49, 0x49)    # matériau Hour Indicator : 494949
NOIR = (0, 0, 0)               # matériau Clock Arm : 000000
ROUGE = (0xB3, 0, 0)           # matériau des secondes : B30000

# Directional Light par défaut : rotation (50, -30, 0) ; direction VERS la lumière
VERS_LUMIERE = normalize((0.32, 0.77, 0.56))


def u(x, y, z):
    """Point Unity -> point rendu.py."""
    return (x, y, -z)


def ciel(c):
    for y in range(c.h):
        t = y / c.h
        haut, bas = (118, 152, 196), (196, 204, 212)
        col = tuple(haut[i] + (bas[i] - haut[i]) * t for i in range(3))
        c.line((0, y), (c.w, y), col, 1.2)


def boite(M, couleur, polys):
    """Cube Unity (côté 1) transformé par M : 6 faces dans le monde."""
    for f, n in zip(FACES_CUBE, NORMALES_CUBE):
        pts = [tuple((M @ np.array([*(np.array(SOMMETS_CUBE[k]) / 2), 1.0]))[:3]) for k in f]
        nm = M[:3, :3] @ np.array(n, dtype=float)
        polys.append((pts, lambert(couleur, nm, VERS_LUMIERE, 0.45)))


def cadran(polys, n=64):
    """Cylinder (rayon 0.5, hauteur 2) échelle (10, 0.2, 10), rotation X 90° :
    un disque de rayon 5, épais de 0.4, centré en 0, face avant vers la caméra."""
    r, e = 5.0, 0.2
    avant = [u(r * cos(2 * pi * i / n), r * sin(2 * pi * i / n), -e) for i in range(n)]
    polys.append((avant, lambert(GRIS_CADRAN, (0, 0, 1), VERS_LUMIERE, 0.45)))
    for i in range(n):
        a, b = 2 * pi * i / n, 2 * pi * (i + 1) / n
        q = [u(r * cos(a), r * sin(a), e), u(r * cos(b), r * sin(b), e),
             u(r * cos(b), r * sin(b), -e), u(r * cos(a), r * sin(a), -e)]
        m = (a + b) / 2
        polys.append((q, lambert(GRIS_CADRAN, (cos(m), sin(m), 0), VERS_LUMIERE, 0.45)))


def indicateurs(polys):
    for h in range(12):
        a = radians(30 * h)
        M = translate(np.eye(4), u(4 * sin(a), 4 * cos(a), -0.25))
        M = rotate(M, radians(-30 * h), (0, 0, 1))
        boite(scale(M, (0.5, 1, 0.1)), HEURES, polys)


def aiguille(polys, angle, pos_y, z, largeur, longueur, couleur):
    """Pivot au centre tourné de `angle` (degrés Unity autour de Z),
    l'aiguille décalée DANS le pivot : c'est le pivot qui tourne."""
    M = rotate(np.eye(4), radians(angle), (0, 0, 1))
    M = translate(M, u(0, pos_y, z))
    boite(scale(M, (largeur, longueur, 0.1)), couleur, polys)


def aiguilles(polys, h, m, s):
    aiguille(polys, -30 * h, 0.75, -0.25, 0.3, 2.5, NOIR)
    aiguille(polys, -6 * m, 1.0, -0.35, 0.2, 4.0, NOIR)
    aiguille(polys, -6 * s, 1.25, -0.45, 0.1, 5.0, ROUGE)


def image(nom, polys, oeil=(0, 1, -10), cible=(0, 1, 0)):
    """Caméra par défaut de Unity : Main Camera en (0, 1, -10), fov 60°.
    Le cadran est dessiné d'abord, le reste ensuite : l'algorithme du peintre
    trie mal un grand disque et de petites boîtes posées dessus (le Z-buffer
    de Unity, lui, compare pixel par pixel)."""
    c = Canvas(w=GW, h=GH)
    ciel(c)
    V = look_at(u(*oeil), u(*cible))
    P = perspective(60, GW / GH, 0.3, 1000)
    fond = []
    cadran(fond)
    c.faces(P @ V, V, fond)
    c.faces(P @ V, V, polys)
    c.save(nom)


# vue de biais, comme dans la fenêtre Scene, pour voir l'épaisseur
BIAIS = dict(oeil=(-7, 6, -11), cible=(0, 0, 0))

# U3 — le cadran seul
p = []
image("u3-cadran.png", p, **BIAIS)

# U4 — les douze heures
p = []
indicateurs(p)
image("u4-heures.png", p)

# U5 — d'abord la seule aiguille des heures, pointée sur midi
p = []
indicateurs(p)
aiguille(p, 0, 0.75, -0.25, 0.3, 2.5, NOIR)
image("u5-aiguille-heures.png", p)

# U5 — les trois aiguilles, pivots à 0 : tout pointe sur midi
p = []
indicateurs(p)
aiguilles(p, 0, 0, 0)
image("u5-aiguilles.png", p)

# U7 — Awake : Quaternion.Euler(0, 0, -30) sur le pivot des heures
p = []
indicateurs(p)
aiguilles(p, 1, 0, 0)
image("u7-une-heure.png", p)

# U8/U9 — l'heure réelle, par crans : 10 h 09 min 35 s (instant choisi)
p = []
indicateurs(p)
aiguilles(p, 10, 9, 35)
image("u9-crans.png", p)

# U10 — continu : même instant, avec les fractions (TotalHours...)
h = 10 + 9 / 60 + 35 / 3600
p = []
indicateurs(p)
aiguilles(p, h, 9 + 35 / 60, 35)
image("u10-continu.png", p)
