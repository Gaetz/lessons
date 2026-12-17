---
layout: section
breadcrumb: Web
---

# Partie 4 — Attaquer le web

<!--
La partie la plus proche du métier des étudiants du BTS SIO SLAM. On comprend
une application web du point de vue de l'attaquant — l'explorer, forcer son
authentification, exploiter ses entrées — puis on en tire les corrections à
apporter dans le code. Deux séances, contre une application web
volontairement vulnérable, lancée en conteneur dans le laboratoire (type OWASP
Juice Shop ou DVWA). Chaque faille exploitée correspond à quelques lignes de
code à écrire autrement. Chaque séance se clôt par des exercices « À vous ».
TODO (enseignant) : figer l'application cible et son mode de lancement (image
Docker de Juice Shop ou DVWA), l'URL/port d'accès depuis la VM, et préparer les
listes de mots (répertoires, mots de passe). Vérifier le comportement exact des
réponses de connexion (message d'échec, redirection) pour l'exercice de force
brute.
-->

---
layout: statement
breadcrumb: Web
---

# On ne vise que la cible du labo

**⚠️ Sonder, forcer ou injecter une application web qu'on n'a pas le droit de tester est une infraction (art. 323-1 à 323-3).**

<!--
Toutes les attaques visent uniquement l'application cible du laboratoire. Accès
et maintien frauduleux, atteinte aux données : c'est du pénal. La seule porte
légale « dans la nature » est un programme de bug bounty — on l'a vu dans
l'introduction du module. On pose cette règle avant de toucher au moindre outil.
-->

---
layout: section
breadcrumb: Web
---

# Séance 1 — Explorer une application web

<!--
À l'issue de cette séance, les étudiants savent : décrire un échange HTTP
(requête, réponse, code de statut) ; interroger un site en Python avec requests ;
extraire des informations d'une page avec BeautifulSoup ; découvrir des pages et
dossiers cachés par force brute.
-->

---
layout: default
breadcrumb: Web
---

# Le web, c'est une requête et une réponse

Le navigateur envoie une **requête** HTTP, le serveur renvoie une **réponse**.

- Une **méthode** : `GET` pour lire, `POST` pour envoyer des données.
- Une **URL** et des **en-têtes**.
- La réponse porte un **code de statut**.

<!--
Le web repose sur un dialogue simple. On pose le vocabulaire minimal avant
d'aller plus loin : méthode, URL, en-têtes du côté requête ; code de statut du
côté réponse. Tout le reste de la séance s'appuie là-dessus.
-->

---
layout: default
breadcrumb: Web
---

# Les codes de statut, premiers indices

| Code | Signification |
|---|---|
| 200 | OK |
| 301 / 302 | redirection |
| 401 / 403 | non autorisé / interdit |
| 404 | introuvable |
| 500 | erreur du serveur |

<!--
Ces codes sont les premiers indices de l'attaquant : un 403 dit « ça existe mais
c'est protégé », un 500 trahit une entrée mal gérée. On apprend à les lire comme
des signaux : ce qui existe, ce qui est protégé, ce qui casse.
-->

---
layout: default
breadcrumb: Web
---

# requests : parler HTTP en Python

```bash
source ~/venv-cyber/bin/activate
pip install requests beautifulsoup4
```

```python
import requests

r = requests.get("http://192.168.56.10/")
print(r.status_code)              # le code de statut
print(r.headers.get("Server"))   # le logiciel serveur, parfois sa version
```

<!--
On installe les deux bibliothèques de la partie dans l'environnement virtuel,
puis en trois lignes on apprend déjà quel serveur tourne — une information de
reconnaissance. r.text[:300] donnerait aussi le début du HTML reçu.
-->

---
layout: default
breadcrumb: Web
---

# BeautifulSoup : lire le HTML

```python
from bs4 import BeautifulSoup

soup = BeautifulSoup(r.text, "html.parser")
for lien in soup.find_all("a"):
    print(lien.get("href"))       # les destinations de liens

for form in soup.find_all("form"):
    print(form.get("action"), form.get("method"))
```

<!--
Une page, c'est du HTML : du texte structuré. BeautifulSoup le parcourt pour en
extraire ce qui nous intéresse — liens, formulaires, commentaires. Les
commentaires HTML oubliés par les développeurs sont une mine : identifiants de
test, chemins internes, notes. On apprend ici à ne jamais en laisser traîner.
-->

---
layout: default
breadcrumb: Web
---

# Découvrir ce qui est caché

```python
base = "http://192.168.56.10"
with open("repertoires.txt", encoding="utf-8", errors="ignore") as f:
    for ligne in f:
        url = f"{base}/{ligne.strip()}"
        r = requests.get(url)
        if r.status_code != 404:   # tout sauf « introuvable »
            print(r.status_code, url)
```

<!--
Beaucoup de pages ne sont liées nulle part : interfaces d'administration,
sauvegardes, fichiers de test. On les trouve en essayant des noms courants, à
partir d'une liste de mots — l'idée du casseur de la partie 2, appliquée aux URL.
Les outils pros gobuster ou dirb font cela plus vite, même principe. Côté
développeur, la leçon est double : ne rien laisser traîner d'accessible, et ne
pas croire qu'une page « non liée » est « cachée » — la sécurité par l'obscurité
n'en est pas une.
-->

---
layout: default
breadcrumb: Web
---

# À vous

- **1.** Affichez le code de statut et l'en-tête `Server` de la cible. Que vous apprend-il ?
- **2.** Extrayez tous les liens de la page d'accueil, puis les formulaires avec leur `action` et `method`.
- **3.** Lancez la force brute de répertoires avec une petite liste. Qu'est-ce que chaque code suggère ?

<!--
Trois exercices, les mains sur le clavier. Le 1 est de la reconnaissance pure.
Le 2 exerce BeautifulSoup. Le 3 fait tourner la découverte par force brute et
demande d'interpréter chaque code de statut trouvé — le réflexe de lecture posé
en début de séance.
-->

---
layout: section
breadcrumb: Web
---

# Séance 2 — Forcer et détourner une application

<!--
À l'issue de cette séance, les étudiants savent : forcer une authentification
par formulaire en Python ; maintenir une session authentifiée avec les cookies ;
expliquer une injection (SQL, script) et pourquoi elle fonctionne ; nommer les
corrections à apporter dans le code.
-->

---
layout: default
breadcrumb: Web
---

# Formulaires, sessions, cookies

```python
import requests

s = requests.Session()
s.post("http://192.168.56.10/login",
       data={"username": "admin", "password": "secret"})
r = s.get("http://192.168.56.10/admin")   # la session porte le cookie
print(r.status_code)
```

<!--
Se connecter, c'est envoyer en POST un identifiant et un mot de passe. Si c'est
bon, le serveur renvoie un cookie de session que le navigateur présente aux
requêtes suivantes pour rester connecté. En Python, un objet Session garde ce
cookie automatiquement — on n'a pas à le gérer à la main.
-->

---
layout: default
breadcrumb: Web
---

# Force brute d'un formulaire

```python
url = "http://192.168.56.10/login"
with open("wordlist.txt", encoding="utf-8", errors="ignore") as f:
    for ligne in f:
        mot = ligne.strip()
        r = requests.post(url, data={"username": "admin", "password": mot})
        if "mot de passe incorrect" not in r.text.lower():  # à adapter
            print(f"[+] Trouvé : {mot}")
            break
```

<!--
On reprend la liste de mots de la partie 2, mais cette fois en ligne, contre le
formulaire. Le critère de réussite dépend de l'application (message d'échec,
redirection, code de statut) : on l'observe d'abord à la main. L'outil hydra
(installé en partie 1) fait cela de façon industrielle.
-->

---
layout: default
breadcrumb: Web
---

# En ligne : lent, visible, limité

Deux différences avec le casseur hors ligne de la partie 2 — et ce sont **les deux leviers de la défense** :

- Chaque essai part sur le réseau : donc **lent** et **visible**.
- Le serveur peut **refuser** après quelques tentatives.

<!--
On insiste sur ces deux différences parce qu'elles annoncent la défense (§ 5) :
le rate limiting et le verrouillage de compte exploitent précisément le fait que
l'attaque en ligne est lente et laisse des traces. Le casseur hors ligne, lui,
est silencieux et rapide — c'est tout l'intérêt de forcer l'attaquant à rester
en ligne.
-->

---
layout: default
breadcrumb: Web
---

# Injection : quand l'entrée devient du code

```
SELECT * FROM users WHERE nom = 'SAISIE' AND mdp = '...'
```

Saisir `' OR '1'='1` comme nom rend la condition **toujours vraie** : c'est l'**injection SQL**.

<!--
La faille web la plus célèbre vient d'une même erreur : mêler les données de
l'utilisateur au code du programme. Si l'application construit sa requête en
collant la saisie, la saisie prend le contrôle de la requête. Sur la cible du
labo, on la teste à la main dans un champ de connexion et on observe le
contournement. On relie ça à requests : la même erreur existe partout où une
entrée est concaténée à une instruction.
-->

---
layout: default
breadcrumb: Web
---

# La même erreur avec du HTML : le XSS

Une saisie contenant `<script>…</script>` est renvoyée telle quelle et **s'exécute chez les autres visiteurs** : c'est le script intersite (XSS).

**⚠️ On n'injecte que dans l'application cible du laboratoire — une injection réelle est une atteinte à un système et à ses données.**

<!--
Même mécanisme que l'injection SQL, mais côté affichage : la donnée utilisateur
n'est pas échappée avant d'être réinsérée dans la page, donc le navigateur
l'exécute comme du code. L'avertissement légal revient ici parce qu'on bascule
en manipulation active d'une cible.
-->

---
layout: default
breadcrumb: Web
---

# Fuzzing et Burp (démonstration)

- **Fuzzer** : bombarder une entrée de valeurs inattendues (très longues, spéciales, malformées) pour voir ce qui casse.
- **Burp Suite** : un intermédiaire entre le navigateur et le site, pour **inspecter et modifier** chaque requête.

<!--
Un 500, un message d'erreur bavard, un comportement anormal révèlent une faille.
Burp Suite est l'outil de référence : il intercepte une requête puis envoie des
variantes. On le voit ici en démonstration (interception, puis envoi de
variantes). On peut l'étendre en Python, mais cela demande une installation
lourde : on s'en tient à la démonstration.
-->

---
layout: default
breadcrumb: Web
---

# Côté développeur : ce qu'on corrigera

| Attaque | Correction |
|---|---|
| Force brute | *rate limiting*, verrouillage, délai, second facteur |
| Injection SQL | **requêtes paramétrées** |
| XSS | **échapper** toute donnée avant affichage |
| Formulaire détourné | jeton **CSRF**, validation côté serveur |

<!--
Chaque attaque de la partie désigne une correction, qu'on mettra en œuvre dans
la partie Défense. Idée clé : on n'a rien exploité qui ne se corrige en quelques
lignes bien placées. Attaquer, pour un développeur, c'est apprendre où mettre
ces lignes.
-->

---
layout: default
breadcrumb: Web
---

# À vous

- **1.** Observez à la main une connexion ratée puis réussie : qu'est-ce qui diffère ? Adaptez le critère de la force brute.
- **2.** Forcez le formulaire avec une liste contenant le bon mot de passe. Combien d'essais ? Et si le compte se verrouillait à trois ?
- **3.** Testez `' OR '1'='1`. Décrivez, puis donnez la requête paramétrée qui l'empêche.
- **4.** Pour chaque correction du tableau, retrouvez l'attaque bloquée et dites où la coder (client ou serveur).

<!--
Quatre exercices qui bouclent la séance. Le 1 affine le critère de la force
brute par l'observation. Le 2 fait le lien direct entre l'attaque et sa
contre-mesure (verrouillage). Le 3 passe de l'exploitation à la correction en
une phrase. Le 4 oblige à placer chaque défense au bon endroit — c'est le
message métier de toute la partie.
-->
