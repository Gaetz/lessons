"""
Images du bloc 3 (le vaisseau, étapes 1 à 6) : v1-espace.png … v6-particules.png.

Pour chaque étape, on rejoue en Python le programme openFrameworks :
- update() est simulé frame par frame (mêmes constantes, mêmes listes,
  même ordre des opérations), avec une graine fixe pour ofRandom ;
- la souris et les clics sont remplacés par un « joueur » scripté
  (voir Joueur) : c'est la seule chose inventée ;
- draw() est reproduit avec rendu.py : même caméra (ofCamera = perspective
  + look_at), mêmes meshes, mêmes couleurs, mêmes textes du HUD.

Pas d'ofLight dans ce bloc : tout est en couleurs unies, comme à l'écran
(les arêtes en drawWireframe donnent la forme).

Le Z-buffer du GPU est remplacé par l'algorithme du peintre : toutes les
primitives 3D (triangles, segments, points) sont triées par profondeur
dans le repère de la caméra, puis dessinées de la plus lointaine à la plus
proche. Un triangle et ses arêtes sont dessinés ensemble, ce qui cache les
arêtes de derrière comme le ferait le test de profondeur.

Lancer depuis ce dossier :  python generer_bloc3.py
"""
import random

from rendu import *  # noqa: F401,F403
from rendu import Canvas, look_at, perspective, rotate, translate, radians, np

FOND_JEU = (5, 3, 20)          # ofBackground(5, 3, 20)
P = perspective(60, 800 / 600, 0.1, 200.0)  # setFov(60), near 0.1, far 200
CIBLE_CAMERA = (0, 0, -20)     # camera.lookAt(glm::vec3(0, 0, -20))

# ------------------------------------------------------------- constantes
ZONE_DEPLACEMENT = 8.0
VITESSE_TIR = 0.8
VITESSE_ENNEMI = 0.15
DISTANCE_COLLISION = 1.2
CADENCE_SPAWN = 25
PARTICULES_PAR_EXPLOSION = 20
DUREE_VIE_PARTICULE = 40
VITESSE_PARTICULE = 0.15
COULEUR_ENNEMI = (1.0, 0.2, 0.2)
COULEUR_AILES = (0.4, 0.6, 1.0)
COULEUR_CORPS = (0.7, 0.8, 1.0)

VAISSEAU_CORPS = [
    (0.0, 0.0, -1.5), (-0.5, -0.2, 0.5), (0.5, -0.2, 0.5),
    (0.0, 0.0, -1.5), (-0.5, -0.2, 0.5), (0.0, 0.3, 0.5),
    (0.0, 0.0, -1.5), (0.5, -0.2, 0.5), (0.0, 0.3, 0.5),
    (-0.5, -0.2, 0.5), (0.5, -0.2, 0.5), (0.0, 0.3, 0.5),
]
VAISSEAU_AILES = [
    (-0.5, -0.2, 0.5), (-1.5, -0.3, 0.7), (-0.3, -0.2, -0.3),
    (0.5, -0.2, 0.5), (1.5, -0.3, 0.7), (0.3, -0.2, -0.3),
]


def sommets_octaedre(t):
    haut, bas = (0, t, 0), (0, -t, 0)
    avant, arriere = (0, 0, t), (0, 0, -t)
    gauche, droite = (-t, 0, 0), (t, 0, 0)
    return [
        haut, avant, droite, haut, droite, arriere,
        haut, arriere, gauche, haut, gauche, avant,
        bas, droite, avant, bas, arriere, droite,
        bas, gauche, arriere, bas, avant, gauche,
    ]


OCTAEDRE = sommets_octaedre(0.5)


def par3(sommets):
    """Mesh sans indices : les sommets sont lus 3 par 3."""
    return [sommets[i:i + 3] for i in range(0, len(sommets), 3)]


def ofmap(v, a, b, c, d):
    return c + (v - a) / (b - a) * (d - c)


def dist(a, b):
    return float(np.linalg.norm(np.subtract(a, b)))


# ------------------------------------------------------------- simulation
class Jeu:
    """L'état du programme. `etape` active les morceaux de update() qui
    existent à cette étape."""

    def __init__(self, etape, graine):
        self.etape = etape
        self.rnd = random.Random(graine)
        # setup() / constructeur de Jeu : 300 étoiles
        self.etoiles = [(self.ofRandom(-20, 20), self.ofRandom(-20, 20), self.ofRandom(-100, 0))
                        for _ in range(300)]
        self.frame = 0
        self.vaisseau = np.zeros(3)
        self.tirs, self.ennemis, self.particules = [], [], []
        self.score, self.vies, self.game_over = 0, 3, False

    def ofRandom(self, a, b):
        return self.rnd.uniform(a, b)

    # -- mousePressed
    def clic(self):
        if self.etape >= 3 and not self.game_over:
            self.tirs.append(self.vaisseau + (0, 0, -1.0))

    # -- update
    def update(self, souris):
        e = self.etape
        if e >= 6:
            self.mettre_a_jour_particules()
        if self.game_over:
            return
        self.frame += 1
        if e >= 2:
            cx = ofmap(souris[0], 0, 800, -ZONE_DEPLACEMENT, ZONE_DEPLACEMENT)
            cy = ofmap(souris[1], 0, 600, ZONE_DEPLACEMENT, -ZONE_DEPLACEMENT)
            self.vaisseau = self.vaisseau + (np.array([cx, cy, 0]) - self.vaisseau) * 0.08  # glm::mix
        if e >= 3:
            for t in self.tirs:
                t[2] -= VITESSE_TIR
            self.tirs = [t for t in self.tirs if not t[2] < -80.0]
        if e >= 4:
            if self.frame % CADENCE_SPAWN == 0:
                self.ennemis.append(np.array([self.ofRandom(-6, 6), self.ofRandom(-4, 4),
                                              self.ofRandom(-60, -40)]))
            for en in self.ennemis:
                en[2] += VITESSE_ENNEMI
            self.ennemis = [en for en in self.ennemis if not en[2] > 10.0]
            self.verifier_collisions()

    def verifier_collisions(self):
        consomme = [False] * len(self.tirs)
        touche = [False] * len(self.ennemis)
        for i, t in enumerate(self.tirs):
            for j, en in enumerate(self.ennemis):
                if touche[j]:
                    continue
                if dist(t, en) < DISTANCE_COLLISION:
                    consomme[i] = touche[j] = True
                    self.score += 100
                    if self.etape >= 6:
                        self.creer_explosion(en, COULEUR_ENNEMI)
                    break
        self.tirs = [t for i, t in enumerate(self.tirs) if not consomme[i]]
        self.ennemis = [en for j, en in enumerate(self.ennemis) if not touche[j]]
        if self.etape < 5:
            return
        apres = []
        for en in self.ennemis:
            if dist(self.vaisseau, en) < DISTANCE_COLLISION * 1.5:
                self.vies -= 1
                if self.etape >= 6:
                    self.creer_explosion(self.vaisseau, COULEUR_AILES)
                if self.vies <= 0:
                    self.game_over = True
                    if self.etape >= 6:
                        self.creer_explosion(self.vaisseau, COULEUR_CORPS)
                        self.creer_explosion(self.vaisseau, COULEUR_AILES)
            else:
                apres.append(en)
        self.ennemis = apres

    # -- particules (étape 6)
    def direction_aleatoire(self):
        while True:
            v = np.array([self.ofRandom(-1, 1), self.ofRandom(-1, 1), self.ofRandom(-1, 1)])
            n = np.linalg.norm(v)
            if 0.01 < n <= 1.0:
                return v / n

    def creer_explosion(self, position, couleur):
        for _ in range(PARTICULES_PAR_EXPLOSION):
            facteur = self.ofRandom(0.5, 1.5)
            self.particules.append({
                "pos": np.array(position, dtype=float),
                "vit": self.direction_aleatoire() * (VITESSE_PARTICULE * facteur),
                "vie": DUREE_VIE_PARTICULE,
                "couleur": couleur,
            })

    def mettre_a_jour_particules(self):
        for p in self.particules:
            p["pos"] = p["pos"] + p["vit"]
            p["vie"] -= 1
        self.particules = [p for p in self.particules if not p["vie"] <= 0]


class Joueur:
    """Remplace la souris et le bouton : vise l'ennemi le plus proche
    (ou suit une trajectoire tranquille s'il n'y en a pas) et tire toutes
    les `cadence` frames. Le choix de la souris n'existe pas dans le code :
    c'est ce qu'un joueur ferait."""

    def __init__(self, cadence=9, viser=True):
        self.cadence, self.viser = cadence, viser

    def souris(self, jeu):
        f = jeu.frame
        x, y = 400 + 220 * sin(f * 0.02), 330 + 60 * sin(f * 0.031)
        if self.viser:
            devant = [en for en in jeu.ennemis if en[2] < -3]
            if devant:
                en = max(devant, key=lambda e: e[2])  # le plus proche
                x = ofmap(en[0], -ZONE_DEPLACEMENT, ZONE_DEPLACEMENT, 0, 800)
                y = ofmap(en[1], ZONE_DEPLACEMENT, -ZONE_DEPLACEMENT, 0, 600)
        return x, y

    def tire(self, jeu):
        return self.cadence > 0 and jeu.frame % self.cadence == 0


def jouer(jeu, joueur, frames):
    for _ in range(frames):
        if joueur.tire(jeu):
            jeu.clic()
        jeu.update(joueur.souris(jeu))


# ------------------------------------------------------------- dessin 3D
class Scene:
    """Collecte les primitives 3D d'une frame puis les peint de la plus
    lointaine à la plus proche (le peintre, à la place du Z-buffer)."""

    def __init__(self, c, V):
        self.c, self.V = c, V
        self.items = []

    def _prof(self, pts):
        return float(np.mean([(self.V @ np.array([*p, 1.0]))[2] for p in pts]))

    def triangles(self, M, tris, couleur, contour=None, largeur=1.5):
        mvp, mv = P @ self.V @ M, self.V @ M
        for tri in tris:
            proj = [self.c.project(mvp, p) for p in tri]
            if any(w <= 0 for *_, w in proj):
                continue
            prof = float(np.mean([(mv @ np.array([*p, 1.0]))[2] for p in tri]))
            ecran = [(x, y) for x, y, *_ in proj]
            self.items.append((prof, "poly", ecran, couleur, contour, largeur))

    def ligne(self, a, b, couleur, largeur):
        pa, pb = self.c.project(P @ self.V, a), self.c.project(P @ self.V, b)
        if pa[3] > 0 and pb[3] > 0:
            self.items.append((self._prof([a, b]), "ligne", (pa[:2], pb[:2]), couleur, largeur))

    def point(self, p, couleur, taille):
        q = self.c.project(P @ self.V, p)
        if q[3] > 0 and abs(q[2]) <= 1:
            self.items.append((self._prof([p]), "point", q[:2], couleur, taille))

    def peindre(self):
        for it in sorted(self.items, key=lambda t: t[0]):
            if it[1] == "poly":
                _, _, ecran, couleur, contour, largeur = it
                self.c.polygon(ecran, couleur)
                if contour is not None:  # drawWireframe : les 3 arêtes du triangle
                    self.c.polyline(ecran, contour, largeur, fermee=True)
            elif it[1] == "ligne":
                _, _, (a, b), couleur, largeur = it
                self.c.line(a, b, couleur, largeur)
            else:  # glPointSize : un carré de `taille` pixels
                _, _, (x, y), couleur, taille = it
                self.c.rect(x - taille / 2, y - taille / 2, taille, taille, couleur)


def camera_vue(jeu):
    if jeu.etape == 1:
        oeil = (0, 2, 12)  # setup() : setPosition(0, 2, 12)
    else:  # draw() : la caméra suit légèrement le vaisseau
        pos = jeu.vaisseau
        oeil = (pos[0] * 0.3, pos[1] * 0.3 + 2.0, 12.0)
    return look_at(oeil, CIBLE_CAMERA)


def dessiner(jeu):
    c = Canvas(fond=FOND_JEU)
    s = Scene(c, camera_vue(jeu))
    e = jeu.etape

    # dessinerEtoiles : ofSetColor(255), glPointSize(2)
    defilement = jeu.frame * 0.2
    for x, y, z in jeu.etoiles:
        zz = np.fmod(z + defilement, 100.0)
        if zz < 0:
            zz += 100.0
        s.point((x, y, zz - 100.0), (255, 255, 255), 2)

    # dessinerVaisseau (plus dessiné après le game over à l'étape 6)
    if e >= 2 and not (e >= 6 and jeu.game_over):
        M = translate(np.eye(4), jeu.vaisseau)
        M = rotate(M, radians(-jeu.vaisseau[0] * 3.0), (0, 0, 1))
        s.triangles(M, par3(VAISSEAU_CORPS), (179, 204, 255), contour=(102, 153, 255), largeur=1.5)
        s.triangles(M, par3(VAISSEAU_AILES), (102, 153, 255))

    # dessinerTirs : vert, ofSetLineWidth(3), segment de 0.8 vers l'arrière
    if e >= 3:
        for t in jeu.tirs:
            s.ligne(t, t + (0, 0, 0.8), (0, 255, 77), 3)

    # dessinerEnnemis : octaèdre qui tourne sur Y puis X
    if e >= 4:
        for en in jeu.ennemis:
            M = translate(np.eye(4), en)
            M = rotate(M, radians(jeu.frame * 2.0), (0, 1, 0))
            M = rotate(M, radians(jeu.frame * 1.4), (1, 0, 0))
            s.triangles(M, par3(OCTAEDRE), (255, 51, 51), contour=(255, 153, 153), largeur=1.5)

    # dessinerParticules : glPointSize(3), alpha = vie / DUREE_VIE_PARTICULE
    if e >= 6:
        for p in jeu.particules:
            r, g, b = p["couleur"]
            a = p["vie"] / DUREE_VIE_PARTICULE
            s.point(p["pos"], (r * 255, g * 255, b * 255, a * 255), 3)

    s.peindre()

    # --- 2D par-dessus la 3D ---
    if e >= 4:
        c.text(20, 30, "SCORE: " + str(jeu.score), (255, 255, 255))
    if e >= 5:
        for i in range(jeu.vies):  # dessinerHud : un triangle par vie
            x, y = 800 - 30 - i * 25, 30
            c.polygon([(x, y - 10), (x - 7, y + 5), (x + 7, y + 5)], (179, 204, 255))
        if jeu.game_over:
            dessiner_game_over(c, jeu)
    return c


def texte_surligne(c, texte, x, y):
    """ofDrawBitmapStringHighlight : fond noir, texte blanc, marge de 4 px
    autour d'une ligne de police bitmap (8 px par caractère)."""
    c.rect(x - 4, y - 14, len(texte) * 8 + 8, 21, (0, 0, 0))
    c.text(x, y, texte, (255, 255, 255))


def dessiner_game_over(c, jeu):
    cx, cy = 800 / 2.0, 600 / 2.0
    c.rect(0, 0, 800, 600, (0, 0, 0, 153))        # voile, alpha 153
    t = 60
    c.line((cx - t, cy - t), (cx + t, cy + t), (255, 26, 26), 8)
    c.line((cx - t, cy + t), (cx + t, cy - t), (255, 26, 26), 8)
    texte_surligne(c, "GAME OVER - Score: " + str(jeu.score), cx - 90, cy + 100)
    texte_surligne(c, "R pour recommencer", cx - 72, cy + 130)


# ------------------------------------------------------------- les étapes
def etape1():
    # Instant : frame 180 (3 s à 60 fps), le tunnel a déjà défilé.
    jeu = Jeu(1, graine=3)
    jouer(jeu, Joueur(cadence=0, viser=False), 180)
    dessiner(jeu).save("v1-espace.png")


def etape2():
    # Instant : souris immobile en (600, 380) depuis 120 frames : le
    # vaisseau est arrivé en (4, -2.13, 0), incliné de -12°.
    jeu = Jeu(2, graine=3)
    for _ in range(120):
        jeu.update((600, 380))
    dessiner(jeu).save("v2-vaisseau.png")


def etape3():
    # Instant : frame 200, la souris balaie l'écran et le joueur clique
    # toutes les 6 frames : une traînée de tirs en vol.
    jeu = Jeu(3, graine=3)
    jouer(jeu, Joueur(cadence=6, viser=False), 200)
    dessiner(jeu).save("v3-tirs.png")


def etape4():
    # Instant : frame 480, le joueur vise l'ennemi le plus proche et tire
    # toutes les 15 frames ; sept ennemis en approche, dont un déjà proche
    # (z vers -13), score affiché.
    jeu = Jeu(4, graine=3)
    jouer(jeu, Joueur(cadence=15), 480)
    dessiner(jeu).save("v4-ennemis.png")


def etape5():
    # Instant : le game over. Le joueur vise et tire pendant 700 frames,
    # puis cesse de tirer et se laisse percuter jusqu'à perdre ses 3 vies.
    jeu = Jeu(5, graine=3)
    jouer(jeu, Joueur(cadence=9), 700)
    sans_tir = Joueur(cadence=0)
    while not jeu.game_over:
        jouer(jeu, sans_tir, 1)
    dessiner(jeu).save("v5-jeu.png")


def etape6():
    # Instant : le vaisseau vient d'être percuté (2 vies restantes). Son
    # explosion bleue a 10 à 16 frames, donc encore bien opaque ; une
    # explosion rouge (ennemi détruit) se disperse au loin. Le joueur tire
    # toutes les 20 frames : moins précis, il finit par se faire toucher.
    # On cherche la première frame qui montre les deux explosions.
    jeu = Jeu(6, graine=3)
    joueur = Joueur(cadence=20)
    while True:
        jouer(jeu, joueur, 1)
        bleues = [p for p in jeu.particules
                  if p["couleur"] == COULEUR_AILES and 24 <= p["vie"] <= 30]
        rouges = [p for p in jeu.particules if p["couleur"] == COULEUR_ENNEMI]
        if len(bleues) >= PARTICULES_PAR_EXPLOSION and rouges and not jeu.game_over:
            break
    print("  etape 6 : frame", jeu.frame, "-", len(jeu.particules), "particules,",
          jeu.vies, "vies, score", jeu.score)
    dessiner(jeu).save("v6-particules.png")


if __name__ == "__main__":
    etape1()
    etape2()
    etape3()
    etape4()
    etape5()
    etape6()
