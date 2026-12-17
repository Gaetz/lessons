---
layout: section
breadcrumb: Python
---

# Partie 2 — Programmer en Python

<!--
Trois séances dans la VM Ubuntu, aucun prérequis en programmation. On installe
d'abord un environnement propre, on apprend la langue (variables, décisions,
boucles), puis les outils qui comptent (fonctions, listes, dictionnaires,
erreurs), et on assemble tout en un casseur de mots de passe hors ligne.
Pourquoi Python : il se lit presque comme de l'anglais, il est livré avec une
immense bibliothèque, et l'essentiel des outils de sécurité est écrit dedans.
C'est l'outil qu'on garde jusqu'à la fin du module.
-->

---
layout: section
breadcrumb: Python
---

# Séance 1 — Premiers pas : venv, variables, boucles

<!--
On pose l'environnement de travail, puis les briques de base du langage :
afficher et saisir, variables et types, décisions, boucles. À la fin de la
séance, l'étudiant sait lancer du code et écrire ses premiers scripts.
-->

---
layout: default
breadcrumb: Python
---

# Ce qu'on saura faire

- Lancer du code Python, à la volée ou depuis un fichier
- Créer, activer un environnement virtuel, y installer une bibliothèque
- Utiliser `print`, `input`, des variables et les types de base
- Écrire des décisions et des boucles

<!--
Objectifs de la séance, annoncés d'entrée. On y revient en clôture pour
vérifier que chacun coche les quatre cases avant de passer à la séance 2.
-->

---
layout: default
breadcrumb: Python
---

# Deux façons de lancer Python

En **interactif**, pour essayer une idée :

```bash
python3
>>> 2 + 2
4
>>> exit()
```

En **script**, un fichier `.py` qu'on exécute :

```bash
echo 'print("Bonjour, hackers !")' > bonjour.py
python3 bonjour.py
```

<!--
L'interactif sert à tester une idée en une ligne. Mais on écrira presque
toujours des scripts : un outil, c'est un fichier qu'on relance et qu'on
partage. Montrer les deux en direct, puis insister sur le script.
-->

---
layout: default
breadcrumb: Python
---

# Un projet = un environnement

```bash
sudo apt install python3-venv     # une seule fois
python3 -m venv ~/venv-cyber      # créer
source ~/venv-cyber/bin/activate  # activer -> (venv-cyber)
pip install requests              # installer DANS l'environnement
deactivate                        # en sortir
```

On active l'environnement au début de chaque séance de Python.

<!--
Les bibliothèques Python ne s'installent pas avec apt mais avec pip. Sous
Ubuntu, pip refuse de travailler hors d'un environnement virtuel : un dossier
isolé avec sa propre copie de Python et ses bibliothèques, pour ne pas polluer
le système. Idée clé : un projet = un environnement, jamais d'installation
« pour tout le système ». On vérifie que l'invite affiche bien (venv-cyber).
-->

---
layout: default
breadcrumb: Python
---

# Afficher, saisir, commenter

```python
print("Quel est votre pseudo ?")  # affiche un texte
pseudo = input("> ")              # lit ce que tape l'utilisateur
print("Salut", pseudo)            # affiche plusieurs choses
# ceci est un commentaire : Python l'ignore
```

<!--
Trois gestes qui reviennent partout : afficher, lire une saisie, commenter.
Le commentaire n'est pas décoratif : il enseigne, on garde l'habitude d'en
mettre. input affiche l'invite entre parenthèses et attend une frappe.
-->

---
layout: default
breadcrumb: Python
---

# Variables et types

```python
age = 17        # int   : un entier
taille = 1.75   # float : un nombre à virgule
nom = "Ada"     # str   : une chaîne de caractères
majeur = False  # bool  : vrai / faux
```

**⚠️ `input` renvoie toujours une chaîne : convertir avec `int(...)`, `float(...)`.**

<!--
Une variable est un nom qui retient une valeur ; Python devine le type. On
inspecte avec type(age), on convertit avec int("42"), str(42), float("1.5").
Le piège classique du débutant : additionner deux saisies et obtenir une
concaténation de texte parce qu'on a oublié de convertir. On y reviendra.
-->

---
layout: default
breadcrumb: Python
---

# Calculer, et mêler texte et variables

```python
a, b = 7, 3
print(a + b, a - b, a * b, a / b, a % b)   # + - * /  et % (le reste)

cible = "192.168.56.10"
port = 80
print(f"Connexion à {cible}:{port}")        # f-string : {…} insère une valeur
```

<!--
Les opérateurs arithmétiques, dont le modulo % (le reste d'une division), qui
resservira. Surtout : les f-strings, la chaîne préfixée par f, façon moderne
de mêler texte et variables. On s'en sert partout dans le module, à présenter
comme le réflexe par défaut pour tout affichage.
-->

---
layout: default
breadcrumb: Python
---

# Décider : if / elif / else

```python
essais = int(input("Combien d'essais ? "))
if essais == 0:
    print("Aucun essai.")
elif essais < 5:
    print("Peu d'essais.")
else:
    print("Beaucoup d'essais !")
```

<!--
Deux points en fin de ligne, puis un bloc indenté de quatre espaces : en
Python c'est l'indentation qui délimite les blocs, pas des accolades. C'est le
point qui déroute le plus au début, insister. Comparaisons : == != < > <= >=,
combinées par and, or, not. Noter le int(...) autour de input.
-->

---
layout: default
breadcrumb: Python
---

# Répéter tant que : while

```python
compteur = 0
while compteur < 3:
    print("essai", compteur)
    compteur = compteur + 1
```

<!--
La boucle while répète tant que la condition reste vraie. Le piège : oublier
de faire évoluer la condition (ici compteur = compteur + 1) et tourner à
l'infini. On le montre volontairement une fois, puis Ctrl-C.
-->

---
layout: default
breadcrumb: Python
---

# Répéter pour chaque : for

```python
for port in [22, 80, 443]:   # chaque valeur d'une liste
    print("port", port)

for i in range(1, 5):        # range(1, 5) -> 1, 2, 3, 4
    print(i)
```

<!--
La boucle for parcourt une séquence : une liste de ports, ou un range. La
boucle for sur une liste de ports, c'est déjà le cœur du scanner écrit en
Bash en partie 1 — on le réécrira bientôt en Python. Attention : range s'arrête
avant la borne haute.
-->

---
layout: default
breadcrumb: Python
---

# À vous

- **1.** Créer, activer `venv-cyber`, y installer `requests`, vérifier avec `pip list`, désactiver.
- **2.** Script qui lit une température en °C et affiche « il gèle / il fait doux / il fait chaud » selon des seuils (penser à convertir la saisie).
- **3.** Afficher la table de multiplication d'un nombre saisi, de 1 à 10, avec une boucle `for` et une f-string.

<!--
Trois exercices qui rejouent les quatre objectifs : venv, conversion de saisie
et décisions, boucle et f-string. Passer dans les rangs ; le piège de
l'exercice 2 est la conversion int/float de la saisie.
-->

---
layout: section
breadcrumb: Python
---

# Séance 2 — Fonctions, structures de données, erreurs

<!--
On passe des briques aux outils : factoriser en fonctions, ranger des données
dans des listes et des dictionnaires, charger des modules, et rattraper les
erreurs. Tout cela servira directement au casseur de la séance 3.
-->

---
layout: default
breadcrumb: Python
---

# Ce qu'on saura faire

- Écrire et appeler une fonction qui renvoie un résultat
- Manipuler des listes et des dictionnaires
- Importer et utiliser un module de la bibliothèque standard
- Rattraper une erreur avec `try` / `except`

<!--
Objectifs de la séance. Chacun est une brique du casseur de mots de passe :
une fonction qui cherche, une structure pour ranger, un module pour les
empreintes, un try/except pour ne pas planter.
-->

---
layout: default
breadcrumb: Python
---

# Les fonctions

```python
def est_pair(n):
    return n % 2 == 0

print(est_pair(10))   # True
print(est_pair(7))    # False
```

<!--
Une fonction est un bloc de code nommé, réutilisable. Elle prend des
paramètres et renvoie un résultat avec return. Découper un outil en petites
fonctions le rend lisible et testable — on y revient à chaque script. Noter le
modulo réutilisé depuis la séance 1.
-->

---
layout: default
breadcrumb: Python
---

# Les listes

```python
ports = [22, 80, 443]
print(ports[0])    # 22  (on compte à partir de 0)
ports.append(8080) # ajouter à la fin
print(len(ports))  # 4   (le nombre d'éléments)

for p in ports:    # parcourir
    print(p)
```

<!--
Une liste retient plusieurs valeurs dans l'ordre. Points à marteler :
l'indexation commence à 0, append ajoute, len compte, et on parcourt avec for.
C'est la structure naturelle pour une liste de ports à scanner.
-->

---
layout: default
breadcrumb: Python
---

# Les dictionnaires

```python
service = {"port": 22, "nom": "ssh", "ouvert": True}
print(service["nom"])        # ssh
service["version"] = "9.0"   # ajouter une paire

for cle, valeur in service.items():
    print(cle, "=", valeur)
```

<!--
Un dictionnaire associe une clé à une valeur — parfait pour décrire quelque
chose. On s'en servira pour ranger les résultats d'un scan : une entrée par
port. Opposer à la liste : la liste ordonne, le dictionnaire nomme.
-->

---
layout: default
breadcrumb: Python
---

# Les modules

```python
import sys       # arguments, sortie du programme
import os        # système de fichiers
import hashlib   # empreintes (séance 3)

print(sys.argv)  # la liste des arguments passés au script
```

<!--
La bibliothèque standard fournit des milliers d'outils tout faits, chargés par
import. Lancé par python3 outil.py 192.168.56.10 80, sys.argv vaut
['outil.py', '192.168.56.10', '80'] — comme les $1, $2 de Bash. Certaines
bibliothèques ne sont pas fournies et s'installent avec pip dans le venv (on
l'a fait avec requests).
-->

---
layout: default
breadcrumb: Python
---

# Rattraper une erreur : try / except

```python
try:
    n = int(input("Un nombre : "))
    print(10 / n)
except ValueError:
    print("Ce n'était pas un nombre.")
except ZeroDivisionError:
    print("Division par zéro impossible.")
```

<!--
Un outil robuste ne s'écroule pas à la première erreur : on rattrape. Essentiel
pour un casseur ou un scanner : des milliers de tentatives échouent, et le
programme doit continuer sans planter. C'est exactement l'esprit du casseur de
la séance 3 — l'échec d'un essai fait simplement passer au suivant.
-->

---
layout: default
breadcrumb: Python
---

# À vous

- **1.** Fonction `cube(n)` qui renvoie le cube, puis cubes de 1 à 5 avec une boucle.
- **2.** À partir d'une liste de ports, une fonction qui renvoie `{port: "inconnu"}` pour chaque port, puis l'afficher.
- **3.** Script qui lit deux nombres et affiche leur division, en rattrapant « zéro » et « pas un nombre ».

<!--
Les trois exercices combinent fonction + boucle, fonction + dictionnaire, et
try/except à deux branches. L'exercice 3 prépare directement la gestion
d'erreurs du casseur complet.
-->

---
layout: section
breadcrumb: Python
---

# Séance 3 — Fichiers et casseur de mots de passe

<!--
La séance d'assemblage : lire un fichier, calculer une empreinte, et réunir
tout ce qu'on sait en un vrai outil — un casseur de mots de passe par
dictionnaire, hors ligne. C'est le point culminant de la partie Python.
-->

---
layout: default
breadcrumb: Python
---

# Ce qu'on saura faire

- Lire un fichier texte ligne par ligne
- Calculer l'empreinte d'un texte avec `hashlib`
- Assembler un casseur de mots de passe par dictionnaire, **hors ligne**

<!--
Objectifs de la séance. Les trois se combinent dans le casseur final : lire une
wordlist, hacher chaque mot, comparer à la cible.
-->

---
layout: default
breadcrumb: Python
---

# On ne vise jamais rien hors du labo

Le casseur travaille **hors ligne**, sur une empreinte fournie dans le laboratoire.

**⚠️ Tester des mots de passe contre un service ou un compte qu'on n'a pas le droit de viser est une tentative d'intrusion (Code pénal art. 323-1).**

<!--
On ouvre la séance par le cadre légal, comme toujours. Tester des mots de passe
contre un service ou un compte non autorisé est une tentative d'intrusion,
punie comme l'acte (art. 323-7 vu en partie 1). Notre casseur reste hors ligne,
sur une empreinte fournie en labo : aucun service attaqué, c'est plus sûr et ça
se relie à l'outil john installé en partie 1.
-->

---
layout: default
breadcrumb: Python
---

# Lire un fichier ligne par ligne

```python
with open("wordlist.txt", encoding="utf-8", errors="ignore") as f:
    for ligne in f:
        mot = ligne.strip()  # enlève le retour à la ligne et les espaces
        print(mot)
```

<!--
Une liste de mots (wordlist) est un simple fichier texte, un mot par ligne. Le
bloc with ferme le fichier automatiquement à la fin, même en cas d'erreur.
strip() est indispensable : sans lui, chaque mot traînerait son retour à la
ligne. On trouve de grandes wordlists toutes faites sous Linux, par exemple
dans /usr/share/wordlists une fois les paquets installés.
-->

---
layout: default
breadcrumb: Python
---

# Les empreintes : hashlib

```python
import hashlib

empreinte = hashlib.sha256("password".encode()).hexdigest()
print(empreinte)
# 5e884898da28047151d0e56f8dc6292773603d0d6aabbdd62a11ef721d1542d8
```

<!--
Un système sérieux ne stocke jamais les mots de passe en clair : il garde
l'empreinte (hash), un condensé irréversible, et la recalcule pour vérifier.
.encode() transforme le texte en octets (ce que hashlib attend), .hexdigest()
donne l'empreinte lisible. Même entrée -> même empreinte, et on ne peut pas
revenir en arrière.
-->

---
layout: statement
breadcrumb: Python
---

# On n'inverse pas une empreinte : on essaie des mots

<!--
La question que tout le monde se pose : si l'empreinte est irréversible,
comment « casser » un mot de passe ? On ne l'inverse pas : on essaie des mots,
un par un, et on compare leurs empreintes à la cible. C'est exactement ce que
fait l'outil john installé en partie 1 — et ce qu'on va coder nous-mêmes.
-->

---
layout: default
breadcrumb: Python
---

# Le cœur du casseur : une fonction

```python
import hashlib

def casser(cible, chemin_wordlist):
    with open(chemin_wordlist, encoding="utf-8", errors="ignore") as f:
        for ligne in f:
            mot = ligne.strip()
            if hashlib.sha256(mot.encode()).hexdigest() == cible:
                return mot   # trouvé : on sort tout de suite
    return None              # la liste est épuisée
```

<!--
On assemble ce qu'on sait. Pour une empreinte cible et une wordlist, la
fonction renvoie le mot trouvé ou None. return coupe la boucle dès qu'on
trouve. On reconnaît : ouverture de fichier, boucle, empreinte, comparaison,
valeur de retour. Chaque brique vient des séances précédentes.
-->

---
layout: default
breadcrumb: Python
---

# Le casseur complet

```python
import hashlib, sys

def casser(cible, chemin_wordlist):
    ...  # la fonction ci-dessus

if len(sys.argv) != 3:
    print(f"Usage : python3 {sys.argv[0]} <sha256> <wordlist.txt>")
    sys.exit(1)

try:
    trouve = casser(sys.argv[1], sys.argv[2])
except FileNotFoundError:
    print("Liste de mots introuvable :", sys.argv[2]); sys.exit(1)

print(f"[+] Trouvé : {trouve}" if trouve else "[-] Aucun mot ne correspond.")
```

<!--
On ajoute la lecture des arguments (sys.argv) et le rattrapage des erreurs
(FileNotFoundError si la wordlist n'existe pas). La fonction casser est celle
de la diapo précédente, repliée ici en ... pour tenir à l'écran. En une
quarantaine de lignes au total, on a un vrai outil qui lit, hache, décide et
résiste aux erreurs.
-->

---
layout: default
breadcrumb: Python
---

# Le lancer : un vrai outil

```bash
# empreinte sha256 du mot « password », fournie par l'enseignant
python3 casseur.py 5e884898da28047151d0e56f8dc6292773603d0d6aabbdd62a11ef721d1542d8 wordlist.txt
# [+] Mot de passe trouvé : password
```

Il rassemble **tout** ce qu'on a appris — et montre pourquoi un mot de passe court ou courant ne protège rien.

<!--
On lance le casseur contre l'empreinte fournie. Il explique, mieux qu'un long
discours, pourquoi un mot de passe court ou courant ne protège rien : la
wordlist le contient. Moment fort de la séance — faire tourner en direct.
-->

---
layout: default
breadcrumb: Python
---

# Côté défense : saler et ralentir

- Des mots de passe **longs et uniques**
- Des empreintes **salées** : un sel différent par compte
- Un algorithme **lent**, conçu exprès

Cela rend le balayage par dictionnaire inutilisable.

<!--
On retourne la perspective : ce qu'on vient d'exploiter, on apprend à le
défendre. Un sel différent par compte casse les tables précalculées ; un
algorithme lent (bcrypt, argon2) rend chaque essai coûteux. On applique ces
règles dans la partie Défense du module. C'est le fil rouge : attaquer pour
savoir où poser la défense.
-->

---
layout: default
breadcrumb: Python
---

# À vous

- **1.** Lancer le casseur contre l'empreinte fournie avec une liste qui contient le bon mot ; le retirer, relancer, vérifier le message d'échec.
- **2.** Ajouter un compteur du nombre de mots essayés avant de trouver (ou d'abandonner).
- **3.** Calculer l'empreinte d'un mot choisi, la donner à un camarade (sans le mot) : saura-t-il la casser ?
- **4. Pour aller plus loin.** Essayer aussi chaque mot en majuscules et suivi de « 123 » (règle de mutation). Effet sur le temps et la couverture ?

<!--
Les exercices font vivre l'outil : succès et échec, instrumentation (compteur),
échange entre camarades, et une première règle de mutation. L'exercice 4 fait
sentir le compromis temps de calcul / nombre de mots de passe couverts —
exactement la tension qu'exploitent les vrais casseurs.
-->
