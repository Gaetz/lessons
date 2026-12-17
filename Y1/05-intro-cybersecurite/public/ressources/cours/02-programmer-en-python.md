# Partie 2 — Programmer en Python

> **Module :** Introduction à la cybersécurité — Linux et Python
> **Sources :** *Black Hat Python*, 2ᵉ édition (Seitz & Arnold, 2021), chapitre 1 ; *Linux Basics for Hackers* (OccupyTheWeb, 2025), chapitre 17 — dont le casseur de mots de passe par exceptions, adapté ici en version hors ligne (voir séance 3)
> **Objectif :** apprendre à programmer en Python en partant de zéro, jusqu'à écrire un vrai outil de sécurité — un casseur de mots de passe qui tourne hors ligne dans le laboratoire.

Cette partie se déroule en **trois séances**, dans la VM Ubuntu. On n'attend aucune connaissance préalable en programmation. On installe d'abord un environnement de travail propre, on apprend la langue (variables, décisions, boucles), puis les outils qui comptent (fonctions, listes, dictionnaires, erreurs), et on termine en assemblant tout cela en un casseur de mots de passe. Chaque séance se clôt par des exercices « À vous ».

Pourquoi Python ? Parce qu'il se lit presque comme de l'anglais, qu'il est livré avec une immense bibliothèque toute faite, et que l'essentiel des outils de sécurité sont écrits dans ce langage. C'est l'outil qu'on gardera jusqu'à la fin du module.

---

## Séance 1 — Premiers pas : venv, variables, boucles

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- lancer du code Python, à la volée ou depuis un fichier ;
- créer et activer un environnement virtuel, et y installer une bibliothèque ;
- utiliser `print` et `input`, des variables et les types de base ;
- écrire des décisions (`if`/`elif`/`else`) et des boucles (`while`, `for`).

### 1. L'interpréteur et le premier script

Python s'utilise de deux façons. En **interactif**, pour essayer une idée :

```bash
python3
>>> 2 + 2
4
>>> print("Bonjour")
Bonjour
>>> exit()
```

Ou en **script**, un fichier `.py` qu'on exécute :

```bash
echo 'print("Bonjour, hackers !")' > bonjour.py
python3 bonjour.py
```

On écrira presque toujours des scripts : un outil, c'est un fichier qu'on relance et qu'on partage.

### 2. L'environnement virtuel (venv)

Les bibliothèques Python ne s'installent pas avec `apt` mais avec `pip`. Et sous Ubuntu, `pip` **refuse** de travailler en dehors d'un **environnement virtuel** : un dossier isolé qui contient sa propre copie de Python et ses bibliothèques, pour ne pas polluer le système.

```bash
sudo apt install python3-venv        # une seule fois
python3 -m venv ~/venv-cyber         # créer l'environnement
source ~/venv-cyber/bin/activate     # l'activer (l'invite affiche (venv-cyber))
pip install requests                 # installer une bibliothèque DANS l'environnement
deactivate                           # en sortir
```

On active l'environnement au début de chaque séance de Python. **Idée clé :** un projet = un environnement. On n'installe jamais une bibliothèque « pour tout le système ».

### 3. Afficher, saisir, commenter

```python
print("Quel est votre pseudo ?")     # affiche un texte
pseudo = input("> ")                  # lit ce que tape l'utilisateur
print("Salut", pseudo)                # affiche plusieurs choses
# ceci est un commentaire : Python l'ignore
```

### 4. Variables et types

Une **variable** est un nom qui retient une valeur. Python devine le **type** :

```python
age = 17            # int   : un entier
taille = 1.75       # float : un nombre à virgule
nom = "Ada"         # str   : une chaîne de caractères
majeur = False      # bool  : vrai / faux
```

On inspecte un type avec `type(age)`. On convertit avec `int("42")`, `str(42)`, `float("1.5")` — indispensable, car `input` renvoie **toujours** une chaîne.

### 5. Calculer et assembler du texte

```python
a = 7
b = 3
print(a + b, a - b, a * b, a / b, a % b)   # + - * /  et % (le reste)

cible = "192.168.56.10"
port = 80
print(f"Connexion à {cible}:{port}")        # une f-string : {…} insère une valeur
```

Les **f-strings** (la chaîne préfixée par `f`) sont la façon moderne de mêler texte et variables. On s'en servira partout.

### 6. Décider : if / elif / else

```python
essais = int(input("Combien d'essais ? "))
if essais == 0:
    print("Aucun essai.")
elif essais < 5:
    print("Peu d'essais.")
else:
    print("Beaucoup d'essais !")
```

Deux points en fin de ligne, puis un bloc **indenté** (quatre espaces) : en Python, c'est l'indentation qui délimite les blocs, pas des accolades. Les comparaisons : `==` (égal), `!=` (différent), `<`, `>`, `<=`, `>=`, combinées par `and`, `or`, `not`.

### 7. Répéter : while et for

```python
# tant que la condition est vraie
compteur = 0
while compteur < 3:
    print("essai", compteur)
    compteur = compteur + 1

# pour chaque valeur d'une séquence
for port in [22, 80, 443]:
    print("port", port)

# range(1, 5) produit 1, 2, 3, 4
for i in range(1, 5):
    print(i)
```

La boucle `for` sur une liste de ports, c'est déjà le cœur du scanner qu'on a écrit en Bash — on le réécrira bientôt en Python.

### Exercices

> **À vous 1.** Créez et activez un environnement virtuel `venv-cyber`. Installez-y `requests`, vérifiez avec `pip list`, puis désactivez l'environnement.

> **À vous 2.** Écrivez un script qui demande une température en degrés Celsius et affiche « il gèle », « il fait doux » ou « il fait chaud » selon des seuils de votre choix. Attention à convertir la saisie en nombre.

> **À vous 3.** Affichez la table de multiplication d'un nombre saisi par l'utilisateur, de 1 à 10, avec une boucle `for` et une f-string.

---

## Séance 2 — Fonctions, structures de données, erreurs

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- écrire et appeler une fonction qui renvoie un résultat ;
- manipuler des listes et des dictionnaires ;
- importer et utiliser un module de la bibliothèque standard ;
- rattraper une erreur avec `try` / `except`.

### 1. Les fonctions

Une **fonction** est un bloc de code nommé, qu'on réutilise. Elle prend des **paramètres** et **renvoie** un résultat avec `return` :

```python
def est_pair(n):
    return n % 2 == 0

print(est_pair(10))     # True
print(est_pair(7))      # False
```

Découper un outil en petites fonctions le rend lisible et testable. On y reviendra à chaque script.

### 2. Les listes

Une **liste** retient plusieurs valeurs, dans l'ordre :

```python
ports = [22, 80, 443]
print(ports[0])         # 22  (on compte à partir de 0)
ports.append(8080)      # ajouter à la fin
print(len(ports))       # 4   (le nombre d'éléments)

for p in ports:         # parcourir
    print(p)
```

### 3. Les dictionnaires

Un **dictionnaire** associe une **clé** à une **valeur** — parfait pour décrire quelque chose :

```python
service = {"port": 22, "nom": "ssh", "ouvert": True}
print(service["nom"])           # ssh
service["version"] = "9.0"      # ajouter une paire

for cle, valeur in service.items():
    print(cle, "=", valeur)
```

On s'en servira pour ranger les résultats d'un scan : une entrée par port.

### 4. Les modules

La **bibliothèque standard** de Python fournit des milliers d'outils tout faits, qu'on charge avec `import` :

```python
import sys          # arguments, sortie du programme
import os           # système de fichiers
import hashlib      # empreintes (on s'en sert en séance 3)

print(sys.argv)     # la liste des arguments passés au script
```

Lancé par `python3 outil.py 192.168.56.10 80`, `sys.argv` vaut `['outil.py', '192.168.56.10', '80']` — comme les `$1`, `$2` de Bash. Certaines bibliothèques ne sont pas fournies et s'installent avec `pip` dans l'environnement virtuel (on l'a fait avec `requests`).

### 5. Gérer les erreurs : try / except

Un outil robuste ne doit pas s'écrouler à la première erreur. On **rattrape** l'erreur :

```python
try:
    n = int(input("Un nombre : "))
    print(10 / n)
except ValueError:
    print("Ce n'était pas un nombre.")
except ZeroDivisionError:
    print("Division par zéro impossible.")
```

C'est essentiel pour un casseur de mots de passe ou un scanner : des milliers de tentatives échouent, et le programme doit continuer sans planter. Dans le chapitre 17 de *Linux Basics for Hackers*, le `try`/`except` est même le cœur du casseur : il tente un mot de passe contre un service FTP et l'exception signale l'échec, ce qui fait passer au suivant. On en garde l'esprit en séance 3, dans une version hors ligne.

### Exercices

> **À vous 1.** Écrivez une fonction `cube(n)` qui renvoie le cube d'un nombre, puis affichez les cubes de 1 à 5 avec une boucle.

> **À vous 2.** Partez d'une liste de ports. Écrivez une fonction qui renvoie un dictionnaire `{port: "inconnu"}` pour chaque port, puis affichez-le.

> **À vous 3.** Écrivez un script qui lit deux nombres au clavier et affiche leur division, en rattrapant proprement le cas « zéro » et le cas « pas un nombre ».

---

## Séance 3 — Fichiers et casseur de mots de passe

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- lire un fichier texte ligne par ligne ;
- calculer l'empreinte d'un texte avec `hashlib` ;
- assembler un casseur de mots de passe par dictionnaire, hors ligne.

> ⚠️ Ce casseur travaille **hors ligne**, sur une empreinte fournie dans le laboratoire. Tester des mots de passe contre un service ou un compte qu'on n'a pas le droit de viser est une tentative d'intrusion (Code pénal art. 323-1). On ne vise jamais rien hors du laboratoire.

**Une adaptation du livre.** Le chapitre 17 de *Linux Basics for Hackers* construit un casseur qui teste des mots de passe contre un service **FTP en ligne**. On en reprend l'idée — parcourir une liste de mots, essayer chacun — mais en version **hors ligne**, contre une empreinte. C'est plus sûr en laboratoire (aucun service à attaquer), cela se relie à l'outil `john` installé en partie 1, et cela prépare directement la défense « empreintes salées et lentes » de la partie Défense.

### 1. Lire un fichier

Une **liste de mots** (*wordlist*) est un simple fichier texte, un mot par ligne. On le lit ainsi :

```python
with open("wordlist.txt", encoding="utf-8", errors="ignore") as f:
    for ligne in f:
        mot = ligne.strip()      # enlève le retour à la ligne et les espaces
        print(mot)
```

Le bloc `with` ferme le fichier automatiquement à la fin, même en cas d'erreur. On trouve de grandes listes de mots toutes faites sous Linux (par exemple dans `/usr/share/wordlists` une fois les paquets installés).

### 2. Les empreintes : hashlib

Un système sérieux ne stocke jamais les mots de passe en clair : il en garde l'**empreinte** (*hash*), un condensé irréversible. Pour vérifier un mot de passe, il en recalcule l'empreinte et la compare.

```python
import hashlib

empreinte = hashlib.sha256("password".encode()).hexdigest()
print(empreinte)
# 5e884898da28047151d0e56f8dc6292773603d0d6aabbdd62a11ef721d1542d8
```

`.encode()` transforme le texte en octets (ce que `hashlib` attend), `.hexdigest()` donne l'empreinte lisible. La même entrée donne toujours la même empreinte ; on ne peut pas revenir en arrière. **Alors comment « casser » un mot de passe ?** On ne l'inverse pas : on **essaie** des mots, un par un, et on compare leurs empreintes à la cible. C'est exactement ce que fait l'outil `john` installé dans la partie 1.

### 3. Construire le casseur, pas à pas

On assemble ce qu'on sait. D'abord une fonction qui, pour une empreinte cible et une liste de mots, renvoie le mot trouvé ou `None` :

```python
import hashlib

def casser(cible, chemin_wordlist):
    with open(chemin_wordlist, encoding="utf-8", errors="ignore") as f:
        for ligne in f:
            mot = ligne.strip()
            if hashlib.sha256(mot.encode()).hexdigest() == cible:
                return mot        # trouvé : on sort tout de suite
    return None                   # la liste est épuisée
```

### 4. Le casseur complet

On ajoute la lecture des arguments et le rattrapage des erreurs :

```python
import hashlib
import sys

def casser(cible, chemin_wordlist):
    with open(chemin_wordlist, encoding="utf-8", errors="ignore") as f:
        for ligne in f:
            mot = ligne.strip()
            if hashlib.sha256(mot.encode()).hexdigest() == cible:
                return mot
    return None

if len(sys.argv) != 3:
    print(f"Usage : python3 {sys.argv[0]} <empreinte_sha256> <wordlist.txt>")
    sys.exit(1)

cible = sys.argv[1]
chemin = sys.argv[2]

try:
    trouve = casser(cible, chemin)
except FileNotFoundError:
    print("Liste de mots introuvable :", chemin)
    sys.exit(1)

if trouve:
    print(f"[+] Mot de passe trouvé : {trouve}")
else:
    print("[-] Aucun mot de la liste ne correspond.")
```

```bash
# empreinte sha256 du mot « password », fournie par l'enseignant
python3 casseur.py 5e884898da28047151d0e56f8dc6292773603d0d6aabbdd62a11ef721d1542d8 wordlist.txt
# [+] Mot de passe trouvé : password
```

En une quarantaine de lignes, on a un vrai outil : il lit un fichier, calcule des empreintes, décide, et résiste aux erreurs. Il rassemble **tout** ce qu'on a appris. Et il explique, mieux qu'un long discours, pourquoi un mot de passe court ou courant ne protège rien : la liste de mots le contient.

**Côté défense**, on en tire les règles qu'on appliquera dans la partie finale : des mots de passe longs et uniques, et surtout des empreintes **salées et lentes** (un sel différent par compte, un algorithme conçu pour être lent), qui rendent ce balayage inutilisable.

### Exercices

> **À vous 1.** Faites tourner le casseur complet contre l'empreinte fournie et une petite liste de mots où figure le bon. Puis retirez le bon mot de la liste et relancez : vérifiez le message d'échec.

> **À vous 2.** Ajoutez un compteur qui affiche, à la fin, combien de mots ont été essayés avant de trouver (ou d'abandonner).

> **À vous 3.** Faites calculer par votre script l'empreinte sha256 d'un mot que vous choisissez, puis donnez cette empreinte à un camarade (sans le mot) : saura-t-il la casser avec sa liste ?

> **À vous 4 — pour aller plus loin.** Modifiez le casseur pour qu'il essaie aussi chaque mot en majuscules et suivi de « 123 » (une règle de mutation simple). Qu'est-ce que cela change sur le temps de calcul et sur le nombre de mots de passe couverts ?
