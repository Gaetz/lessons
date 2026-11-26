"""
Petit moteur de rendu logiciel pour illustrer les étapes du module 04.

Il refait, en Python, ce que font les programmes openFrameworks : mêmes
matrices (conventions glm), même fenêtre 800 x 600, même fond. Les images
produites sont des « captures » reconstituées ; une vraie capture d'écran
du programme peut les remplacer, à nom constant.

Utilisation (depuis un script generer_*.py du même dossier) :

    from rendu import *
    c = Canvas()                       # 800 x 600, fond (26, 26, 31)
    V = look_at((0, 0, 6), (0, 0, 0), (0, 1, 0))
    P = perspective(45, 800 / 600, 0.1, 50)
    M = rotate(np.eye(4), radians(30), (0, 1, 0))
    x, y = c.project(P @ V @ M, (1, 1, 1))[:2]
    c.line((10, 10), (100, 100), (255, 255, 255))
    c.text(20, 30, "ETAPE 1B", (200, 200, 200))
    c.save("1b-aretes.png")

Toutes les coordonnées de dessin sont en pixels de la fenêtre (Y vers le
bas), comme ofDrawLine / ofDrawCircle / ofDrawBitmapString.
"""
from math import radians, sin, cos, tan, pi, sqrt  # noqa: F401  (réexportés)
import os

import numpy as np
from PIL import Image, ImageDraw, ImageFont

W, H = 800, 600
FOND = (26, 26, 31)
SS = 3  # suréchantillonnage : on dessine 3x plus grand puis on réduit (anticrénelage)

_DOSSIER = os.path.dirname(os.path.abspath(__file__))
_POLICES = [
    "C:/Windows/Fonts/consola.ttf",
    "C:/Windows/Fonts/DejaVuSansMono.ttf",
    "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
]


# ---------------------------------------------------------------- matrices
# Mêmes conventions que glm : matrices 4x4 en colonnes, on écrit P @ V @ M @ p.

def vec(*a):
    return np.array(a if len(a) > 1 else a[0], dtype=float)


def normalize(v):
    v = np.asarray(v, dtype=float)
    return v / np.linalg.norm(v)


def translate(m, t):
    r = np.eye(4)
    r[:3, 3] = t
    return m @ r


def scale(m, s):
    s = np.broadcast_to(np.asarray(s, dtype=float), (3,))
    r = np.diag([s[0], s[1], s[2], 1.0])
    return m @ r


def rotate(m, angle, axe):
    """glm::rotate(m, angle_en_radians, axe)"""
    x, y, z = normalize(axe)
    c, s = cos(angle), sin(angle)
    k = 1 - c
    r = np.eye(4)
    r[:3, :3] = [
        [c + x * x * k, x * y * k - z * s, x * z * k + y * s],
        [y * x * k + z * s, c + y * y * k, y * z * k - x * s],
        [z * x * k - y * s, z * y * k + x * s, c + z * z * k],
    ]
    return m @ r


def look_at(oeil, cible, haut=(0, 1, 0)):
    """glm::lookAt : la matrice de vue (l'inverse de la caméra)."""
    oeil = np.asarray(oeil, dtype=float)
    f = normalize(np.asarray(cible, dtype=float) - oeil)
    s = normalize(np.cross(f, haut))
    u = np.cross(s, f)
    m = np.eye(4)
    m[0, :3], m[1, :3], m[2, :3] = s, u, -f
    m[0, 3], m[1, 3], m[2, 3] = -s @ oeil, -u @ oeil, f @ oeil
    return m


def perspective(fov_deg, aspect, near, far):
    """glm::perspective, fov vertical en degrés (glm prend des radians :
    le code écrit glm::radians(fov))."""
    t = tan(radians(fov_deg) / 2)
    m = np.zeros((4, 4))
    m[0, 0] = 1 / (aspect * t)
    m[1, 1] = 1 / t
    m[2, 2] = -(far + near) / (far - near)
    m[2, 3] = -2 * far * near / (far - near)
    m[3, 2] = -1
    return m


def ortho(gauche, droite, bas, haut, near, far):
    m = np.eye(4)
    m[0, 0] = 2 / (droite - gauche)
    m[1, 1] = 2 / (haut - bas)
    m[2, 2] = -2 / (far - near)
    m[0, 3] = -(droite + gauche) / (droite - gauche)
    m[1, 3] = -(haut + bas) / (haut - bas)
    m[2, 3] = -(far + near) / (far - near)
    return m


# ---------------------------------------------------------------- données
# Le cube des étapes 0A-1F, tel que dans le code.

SOMMETS_CUBE = [
    (-1, -1, 1), (1, -1, 1), (-1, 1, 1), (1, 1, 1),
    (-1, -1, -1), (1, -1, -1), (-1, 1, -1), (1, 1, -1),
]
ARETES_CUBE = [
    (0, 1), (1, 3), (3, 2), (2, 0),
    (4, 5), (5, 7), (7, 6), (6, 4),
    (0, 4), (1, 5), (2, 6), (3, 7),
]
FACES_CUBE = [
    (0, 1, 3, 2), (5, 4, 6, 7), (1, 5, 7, 3),
    (4, 0, 2, 6), (2, 3, 7, 6), (4, 5, 1, 0),
]
NORMALES_CUBE = [(0, 0, 1), (0, 0, -1), (1, 0, 0), (-1, 0, 0), (0, 1, 0), (0, -1, 0)]
COULEURS_FACES = [  # ofFloatColor du code, en 0-255
    (77, 153, 255), (255, 77, 77), (77, 255, 77),
    (255, 255, 77), (255, 128, 0), (179, 77, 255),
]


# ---------------------------------------------------------------- dessin

class Canvas:
    def __init__(self, fond=FOND, w=W, h=H):
        self.w, self.h = w, h
        self.img = Image.new("RGB", (w * SS, h * SS), tuple(fond))
        self.d = ImageDraw.Draw(self.img, "RGBA")
        self._polices = {}

    # -- projection -------------------------------------------------------
    def project(self, mvp, p):
        """Sommet -> (x_pixel, y_pixel, z_ndc, w). Division par w puis
        viewport, Y retourné (l'écran a Y vers le bas)."""
        q = mvp @ np.array([p[0], p[1], p[2], 1.0])
        w = q[3]
        ndc = q[:3] / w
        x = (ndc[0] + 1) / 2 * self.w
        y = (1 - ndc[1]) / 2 * self.h
        return x, y, ndc[2], w

    # -- primitives (coordonnées fenêtre) --------------------------------
    def _s(self, pts):
        return [(x * SS, y * SS) for x, y in pts]

    def line(self, a, b, couleur, largeur=1):
        self.d.line(self._s([a, b]), fill=_c(couleur), width=max(1, round(largeur * SS)))

    def polyline(self, pts, couleur, largeur=1, fermee=False):
        pts = list(pts)
        if fermee:
            pts = pts + pts[:1]
        self.d.line(self._s(pts), fill=_c(couleur), width=max(1, round(largeur * SS)), joint="curve")

    def circle(self, centre, rayon, couleur, plein=True, largeur=1):
        x, y = centre
        r = rayon
        box = [(x - r) * SS, (y - r) * SS, (x + r) * SS, (y + r) * SS]
        if plein:
            self.d.ellipse(box, fill=_c(couleur))
        else:
            self.d.ellipse(box, outline=_c(couleur), width=max(1, round(largeur * SS)))

    def rect(self, x, y, w, h, couleur, plein=True, largeur=1):
        box = [x * SS, y * SS, (x + w) * SS, (y + h) * SS]
        if plein:
            self.d.rectangle(box, fill=_c(couleur))
        else:
            self.d.rectangle(box, outline=_c(couleur), width=max(1, round(largeur * SS)))

    def polygon(self, pts, couleur, contour=None, largeur=1):
        self.d.polygon(self._s(pts), fill=_c(couleur))
        if contour is not None:
            self.polyline(pts, contour, largeur, fermee=True)

    def text(self, x, y, texte, couleur=(200, 200, 200), taille=13):
        """Comme ofDrawBitmapString : (x, y) est la ligne de base du texte."""
        f = self._police(taille)
        self.d.text((x * SS, y * SS), texte, font=f, fill=_c(couleur), anchor="ls")

    def _police(self, taille):
        if taille not in self._polices:
            for chemin in _POLICES:
                if os.path.exists(chemin):
                    self._polices[taille] = ImageFont.truetype(chemin, taille * SS)
                    break
            else:
                self._polices[taille] = ImageFont.load_default()
        return self._polices[taille]

    # -- 3D ---------------------------------------------------------------
    def faces(self, mvp, model_view, liste, contour=None, largeur=1, culling=True):
        """Dessine des polygones 3D, du plus loin au plus proche (algorithme
        du peintre — le Z-buffer du GPU fait mieux, pixel par pixel).
        liste : [(points_3d_objet, couleur), ...]"""
        a_dessiner = []
        for pts, couleur in liste:
            proj = [self.project(mvp, p) for p in pts]
            if any(w <= 0 for *_, w in proj):
                continue
            ecran = [(x, y) for x, y, *_ in proj]
            if culling and _aire(ecran) >= 0:  # sens horaire à l'écran = face de dos
                continue
            prof = np.mean([(model_view @ np.array([*p, 1.0]))[2] for p in pts])
            a_dessiner.append((prof, ecran, couleur))
        for _, ecran, couleur in sorted(a_dessiner, key=lambda t: t[0]):
            self.polygon(ecran, couleur, contour, largeur)

    def segments(self, mvp, points, aretes, couleur, largeur=1):
        """Fil de fer : une ligne par arête, après projection."""
        proj = [self.project(mvp, p) for p in points]
        for a, b in aretes:
            if proj[a][3] > 0 and proj[b][3] > 0:
                self.line(proj[a][:2], proj[b][:2], couleur, largeur)

    # -- sortie -----------------------------------------------------------
    def save(self, nom):
        chemin = nom if os.path.isabs(nom) else os.path.join(_DOSSIER, nom)
        self.img.resize((self.w, self.h), Image.LANCZOS).save(chemin, optimize=True)
        print("ecrit", os.path.relpath(chemin, _DOSSIER))


def _c(couleur):
    return tuple(int(round(v)) for v in couleur)


def _aire(pts):
    """Aire signée à l'écran (Y vers le bas) : négative = sens anti-horaire
    vu par l'utilisateur = face avant."""
    s = 0
    for i in range(len(pts)):
        x1, y1 = pts[i]
        x2, y2 = pts[(i + 1) % len(pts)]
        s += x1 * y2 - x2 * y1
    return s / 2


def lambert(couleur, normale_monde, vers_lumiere, ambiante=0.2):
    """Éclairage diffus simple : couleur * (ambiante + max(0, n·l))."""
    k = ambiante + max(0.0, float(np.dot(normalize(normale_monde), normalize(vers_lumiere))))
    return tuple(min(255, v * k) for v in couleur)
