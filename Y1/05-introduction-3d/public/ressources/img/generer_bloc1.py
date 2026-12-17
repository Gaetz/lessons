"""
Images du bloc 1 (étapes 0A à 0E) : on refait, en Python, le draw() de
chaque programme cube_0*_*/ofApp.cpp, avec ses couleurs, ses épaisseurs
et ses textes d'aide.

    python generer_bloc1.py        (depuis public/ressources/img)

Écrit 0a-objet.png, 0b-monde.png, 0c-vue.png, 0d-projection.png et
0d-ortho.png (0D après un appui sur O), 0e-trajet.png.

Instant choisi pour ce qui dépend de l'utilisateur ou du temps :
  - souris en (500, 350)  -> angleY = 45°, angleX = 30° (cubes A de 0B, 0D et 0E) ;
  - ofGetElapsedTimef() = 0.4 s  -> le cube B a tourné de 0.4 radian ;
  - caméra (0C, 0D, 0E) : valeurs initiales du .h, aucune touche enfoncée
    (camAngle = 0, camHauteur = 3, camDistance = 8).
"""
import numpy as np

from rendu import Canvas, look_at, perspective, ortho, rotate, translate, scale
from rendu import radians, sin, cos, SOMMETS_CUBE, ARETES_CUBE

SOURIS_X, SOURIS_Y = 500, 350
TEMPS = 0.4
LARGEUR, HAUTEUR = 800, 600

SOMMETS = [np.array(p, dtype=float) for p in SOMMETS_CUBE]
ARETES = ARETES_CUBE
SOMMET_SUIVI = 3

GRIS_TEXTE = (200, 200, 200)
JAUNE = (255, 200, 0)
BLANC = (255, 255, 255)
BLEU_B = (100, 180, 255)


# ------------------------------------------------------------ outils du code

def of_map(v, a, b, c, d):
    return c + (v - a) / (b - a) * (d - c)


def formater(v):
    """formater(float) : ofToString(v, 2) complété à gauche jusqu'à 6 caractères."""
    return f"{v:.2f}".rjust(6)


def formater4(v):
    """formater(const glm::vec4&)"""
    return "(" + " ".join(formater(x) for x in v[:4]) + ")"


def h(p):
    """glm::vec4(p, 1.0f)"""
    return np.array([p[0], p[1], p[2], 1.0])


def vers_ecran_naif(p, echelle):
    return (LARGEUR / 2 + p[0] * echelle, HAUTEUR / 2 - p[1] * echelle)


def afficher_matrice(c, nom, m, x, y):
    c.text(x, y, nom, GRIS_TEXTE)
    for ligne in range(4):
        texte = "".join(formater(m[ligne, col]) + " " for col in range(4))
        c.text(x, y + 16 + ligne * 14, texte, GRIS_TEXTE)


def model_a_souris(rotation=True):
    angle_y = of_map(SOURIS_X, 0, LARGEUR, -180, 180)
    angle_x = of_map(SOURIS_Y, 0, HAUTEUR, -180, 180)
    m = translate(np.eye(4), (-2, 0, 0))
    if rotation:
        m = rotate(m, radians(angle_y), (0, 1, 0))
        m = rotate(m, radians(angle_x), (1, 0, 0))
    return m


def model_b():
    m = translate(np.eye(4), (2.5, 0, 0))
    m = rotate(m, TEMPS, (0, 1, 0))
    return scale(m, 0.5)


def vue_camera(cam_angle=0.0, cam_hauteur=3.0, cam_distance=8.0):
    a = radians(cam_angle)
    pos = np.array([sin(a) * cam_distance, cam_hauteur, cos(a) * cam_distance])
    return pos, look_at(pos, (0, 0, 0), (0, 1, 0))


# ------------------------------------------------------------------- 0A

def etape_0a():
    c = Canvas()
    E = 80.0

    # axes : X rouge (3 unités), Y vert, Z = un point bleu
    origine = vers_ecran_naif((0, 0, 0), E)
    c.line(origine, vers_ecran_naif((3, 0, 0), E), (255, 0, 0), 2)
    c.line(origine, vers_ecran_naif((0, 3, 0), E), (0, 255, 0), 2)
    c.circle(origine, 4, (0, 0, 255))

    ecran = [vers_ecran_naif(p, E) for p in SOMMETS]

    # arêtes (l'épaisseur 2 des axes est toujours active)
    for a, b in ARETES:
        c.line(ecran[a], ecran[b], BLANC, 2)

    # sommets et coordonnées
    for i, p in enumerate(SOMMETS):
        c.circle(ecran[i], 4, JAUNE)
        texte = f"{i} ({p[0]:.0f}, {p[1]:.0f}, {p[2]:.0f})"
        decalage = -10 if p[2] > 0 else 20
        c.text(ecran[i][0] + 8, ecran[i][1] + decalage, texte, JAUNE)

    c.text(20, 30, "ETAPE 0A - Espace objet", GRIS_TEXTE)
    c.text(20, 50, "Les sommets sont definis autour du centre de l'objet.", GRIS_TEXTE)
    c.text(20, 66, "Affichage naif : on ignore z -> on ne voit qu'un carre.", GRIS_TEXTE)
    c.save("0a-objet.png")


# ------------------------------------------------------------------- 0B

def etape_0b():
    c = Canvas()
    E = 80.0
    model_a = model_a_souris()
    mb = model_b()

    # axes du monde, une unité
    origine = vers_ecran_naif((0, 0, 0), E)
    c.line(origine, vers_ecran_naif((1, 0, 0), E), (255, 0, 0), 2)
    c.line(origine, vers_ecran_naif((0, 1, 0), E), (0, 255, 0), 2)

    def dessiner_cube(model, couleur):
        ecran = [vers_ecran_naif(model @ h(p), E) for p in SOMMETS]
        for a, b in ARETES:
            c.line(ecran[a], ecran[b], couleur, 2)

    dessiner_cube(model_a, BLANC)
    dessiner_cube(mb, BLEU_B)

    c.text(20, 30, "ETAPE 0B - Objet -> Monde (MODEL)", GRIS_TEXTE)
    afficher_matrice(c, "MODEL du cube A", model_a, 20, 60)

    local = h(SOMMETS[SOMMET_SUIVI])
    monde = model_a @ local
    y = HAUTEUR - 50
    c.text(20, y, f"Sommet {SOMMET_SUIVI} du cube A (cercle jaune)", JAUNE)
    c.text(20, y + 14, "objet          " + formater4(local), GRIS_TEXTE)
    c.text(20, y + 28, "monde = M * p  " + formater4(monde), GRIS_TEXTE)

    c.circle(vers_ecran_naif(monde, E), 8, JAUNE, plein=False, largeur=2)
    c.save("0b-monde.png")


# ------------------------------------------------------------------- 0C

def etape_0c():
    c = Canvas()
    E = 50.0
    model_a = translate(np.eye(4), (-2, 0, 0))  # plus de rotation en 0C
    mb = model_b()
    pos, view = vue_camera()

    # grille du sol, en coordonnées monde, y = -1.5
    for i in range(-5, 6):
        for p, q in (((i, -1.5, -5), (i, -1.5, 5)), ((-5, -1.5, i), (5, -1.5, i))):
            a = vers_ecran_naif(view @ h(p), E)
            b = vers_ecran_naif(view @ h(q), E)
            c.line(a, b, (70, 70, 70), 1)

    def dessiner_cube(model, couleur):
        ecran = [vers_ecran_naif(view @ model @ h(p), E) for p in SOMMETS]
        for a, b in ARETES:
            c.line(ecran[a], ecran[b], couleur, 2)

    dessiner_cube(model_a, BLANC)
    dessiner_cube(mb, BLEU_B)

    c.text(20, 30, "ETAPE 0C - Monde -> Vue (VIEW)", GRIS_TEXTE)
    afficher_matrice(c, "VIEW", view, 20, 60)

    retour = np.linalg.inv(view) @ np.array([0, 0, 0, 1.0])
    y = HAUTEUR - 64
    c.text(20, y, "position camera         (" + formater(pos[0]) + " "
           + formater(pos[1]) + " " + formater(pos[2]) + ")", GRIS_TEXTE)
    c.text(20, y + 14, "inverse(view) * (0,0,0) (" + formater(retour[0]) + " "
           + formater(retour[1]) + " " + formater(retour[2]) + ")", GRIS_TEXTE)
    c.text(20, y + 42, "Fleches : tourner / monter.  W/S : distance (aucun effet ici !)", GRIS_TEXTE)
    c.save("0c-vue.png")


# ------------------------------------------------------------------- 0D

def projeter(vue, projection):
    """La fonction projeter() du code : None si le point est derrière la caméra."""
    if vue[2] > -0.1:
        return None
    clip = projection @ vue
    ndc = clip[:3] / clip[3]
    return ((ndc[0] + 1) * 0.5 * LARGEUR, (1 - ndc[1]) * 0.5 * HAUTEUR)


def etape_0d(est_ortho, nom, trajet=False):
    c = Canvas()
    E = 50.0
    model_a = model_a_souris()
    mb = model_b()
    _, view = vue_camera()

    if est_ortho:
        demi_l = LARGEUR / 2 / E
        demi_h = HAUTEUR / 2 / E
        projection = ortho(-demi_l, demi_l, -demi_h, demi_h, 0.1, 100)
    else:
        projection = perspective(45, LARGEUR / HAUTEUR, 0.1, 100)

    # grille : une ligne n'est dessinée que si ses deux bouts sont visibles
    for i in range(-5, 6):
        for p, q in (((i, -1.5, -5), (i, -1.5, 5)), ((-5, -1.5, i), (5, -1.5, i))):
            a = projeter(view @ h(p), projection)
            b = projeter(view @ h(q), projection) if a else None
            if a and b:
                c.line(a, b, (70, 70, 70), 1)

    def dessiner_cube(model, couleur):
        ecran = [projeter(view @ model @ h(p), projection) for p in SOMMETS]
        for a, b in ARETES:
            if ecran[a] and ecran[b]:
                c.line(ecran[a], ecran[b], couleur, 2)

    dessiner_cube(model_a, BLANC)
    dessiner_cube(mb, BLEU_B)

    titre = "ETAPE 0E - Trajet d'un sommet : " if trajet else "ETAPE 0D - Projection : "
    c.text(20, 20, titre + ("ORTHOGRAPHIQUE" if est_ortho else "PERSPECTIVE"),
           GRIS_TEXTE)
    afficher_matrice(c, "MODEL (cube A)", model_a, 20, 44)
    afficher_matrice(c, "VIEW", view, 290, 44)
    afficher_matrice(c, "PROJECTION", projection, 560, 44)

    if trajet:
        afficher_trajet(c, model_a, view, projection)

    c.text(20, HAUTEUR - 12, "Souris : cube A   Fleches : camera   W/S : distance   O : ortho",
           (150, 150, 150))
    c.save(nom)


# ------------------------------------------------------------------- 0E

def afficher_trajet(c, model_a, view, projection):
    """afficherTrajet(modelA, view, projection, 20, hauteur - 112) de 0E."""
    x, y = 20, HAUTEUR - 112
    objet = h(SOMMETS[SOMMET_SUIVI])
    monde = model_a @ objet
    vue = view @ monde
    clip = projection @ vue
    ndc = clip / clip[3]
    pixel = projeter(vue, projection)
    if pixel:
        c.circle(pixel, 8, JAUNE, plein=False, largeur=2)
    c.text(x, y, f"Trajet du sommet {SOMMET_SUIVI} du cube A", JAUNE)
    c.text(x, y + 14, "objet              " + formater4(objet), GRIS_TEXTE)
    c.text(x, y + 28, "monde  = M * objet " + formater4(monde), GRIS_TEXTE)
    c.text(x, y + 42, "vue    = V * monde " + formater4(vue), GRIS_TEXTE)
    c.text(x, y + 56, "clip   = P * vue   " + formater4(clip), GRIS_TEXTE)
    c.text(x, y + 70, "NDC    = clip / w  " + formater4(ndc), GRIS_TEXTE)
    c.text(x, y + 84, f"pixel              ({pixel[0]:.0f}, {pixel[1]:.0f})" if pixel
           else "pixel              (derriere la camera)", GRIS_TEXTE)


if __name__ == "__main__":
    etape_0a()
    etape_0b()
    etape_0c()
    etape_0d(False, "0d-projection.png")
    etape_0d(True, "0d-ortho.png")
    etape_0d(False, "0e-trajet.png", trajet=True)
