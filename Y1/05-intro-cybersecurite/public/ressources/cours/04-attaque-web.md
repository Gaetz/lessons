# Partie 4 — Attaquer le web

> **Module :** Introduction à la cybersécurité — Linux et Python
> **Source :** *Black Hat Python*, 2ᵉ édition (Seitz & Arnold, 2021), chapitres 5 et 6
> **Objectif :** la partie la plus proche de votre métier. Comprendre une application web du point de vue de l'attaquant — l'explorer, forcer son authentification, exploiter ses entrées — puis en tirer les corrections à apporter dans le code.

Cette partie se déroule en **deux séances**, contre une application web volontairement vulnérable, lancée en conteneur dans le laboratoire (type OWASP Juice Shop ou DVWA). Pour un développeur du BTS SIO SLAM, c'est ici que l'attaque éclaire le plus directement le travail quotidien : chaque faille qu'on exploite correspond à quelques lignes de code à écrire autrement. Chaque séance se clôt par des exercices « À vous ».

> ⚠️ Toutes les attaques visent **uniquement** l'application cible du laboratoire. Sonder, forcer ou injecter une application web qu'on n'a pas le droit de tester est une infraction (accès et maintien frauduleux, atteinte aux données — art. 323-1 à 323-3). La seule porte légale « dans la nature » est un programme de *bug bounty* (revoir l'introduction).

<!--
TODO (enseignant) : figer l'application cible et son mode de lancement (image
Docker de Juice Shop ou DVWA), l'URL/port d'accès depuis la VM, et préparer les
listes de mots (répertoires, mots de passe). Vérifier le comportement exact des
réponses de connexion (message d'échec, redirection) pour l'exercice de force brute.
-->

---

## Séance 1 — Explorer une application web

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- décrire un échange HTTP (requête, réponse, code de statut) ;
- interroger un site en Python avec `requests` ;
- extraire des informations d'une page avec BeautifulSoup ;
- découvrir des pages et dossiers cachés par force brute.

### 1. Le web en bref : HTTP

Le web repose sur un dialogue simple : le navigateur envoie une **requête** HTTP, le serveur renvoie une **réponse**. Une requête a une **méthode** (`GET` pour lire, `POST` pour envoyer des données), une **URL**, et des **en-têtes**. La réponse porte un **code de statut** :

| Code | Signification |
|---|---|
| 200 | OK |
| 301 / 302 | redirection |
| 401 / 403 | non autorisé / interdit |
| 404 | introuvable |
| 500 | erreur du serveur |

Ces codes sont les premiers indices de l'attaquant : un `403` dit « ça existe mais c'est protégé », un `500` trahit une entrée mal gérée.

### 2. requests : parler HTTP en Python

On installe les deux bibliothèques de la partie dans l'environnement virtuel :

```bash
source ~/venv-cyber/bin/activate
pip install requests beautifulsoup4
```

```python
import requests

r = requests.get("http://192.168.56.10/")
print(r.status_code)                 # le code de statut
print(r.headers.get("Server"))       # le logiciel serveur, parfois sa version
print(r.text[:300])                  # le début du HTML reçu
```

En trois lignes, on apprend déjà quel serveur tourne — une information de reconnaissance.

### 3. BeautifulSoup : lire le HTML

Une page, c'est du HTML : du texte structuré. BeautifulSoup le parcourt pour en extraire ce qui nous intéresse — liens, formulaires, commentaires.

```python
from bs4 import BeautifulSoup

soup = BeautifulSoup(r.text, "html.parser")
for lien in soup.find_all("a"):
    print(lien.get("href"))          # toutes les destinations de liens

for form in soup.find_all("form"):
    print(form.get("action"), form.get("method"))   # les formulaires
```

Les commentaires HTML (`<!-- -->`) oubliés par les développeurs sont une mine : identifiants de test, chemins internes, notes. On apprend ici à ne jamais en laisser.

### 4. Découvrir ce qui est caché

Beaucoup de pages ne sont liées nulle part : interfaces d'administration, sauvegardes, fichiers de test. On les trouve en **essayant** des noms courants, à partir d'une liste de mots — exactement l'idée du casseur de la partie 2, appliquée aux URL :

```python
import requests

base = "http://192.168.56.10"
with open("repertoires.txt", encoding="utf-8", errors="ignore") as f:
    for ligne in f:
        chemin = ligne.strip()
        url = f"{base}/{chemin}"
        r = requests.get(url)
        if r.status_code != 404:                 # tout sauf « introuvable »
            print(r.status_code, url)
```

Les outils professionnels `gobuster` ou `dirb` font cela en plus rapide, mais le principe est le même. **Côté développeur**, la leçon est double : ne rien laisser traîner d'accessible, et ne pas croire qu'une page « non liée » est une page « cachée » — la sécurité par l'obscurité n'en est pas une.

### Exercices

> **À vous 1.** Avec `requests`, affichez le code de statut et l'en-tête `Server` de l'application cible. Que vous apprend-il ?

> **À vous 2.** Extrayez avec BeautifulSoup tous les liens de la page d'accueil, puis tous les formulaires avec leur `action` et leur `method`.

> **À vous 3.** Lancez la force brute de répertoires contre la cible avec une petite liste fournie. Listez les chemins trouvés et leur code de statut, et dites ce que chaque code suggère.

---

## Séance 2 — Forcer et détourner une application

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- forcer une authentification par formulaire en Python ;
- maintenir une session authentifiée avec les cookies ;
- expliquer une injection (SQL, script) et pourquoi elle fonctionne ;
- nommer les corrections à apporter dans le code.

### 1. Formulaires, sessions, cookies

Se connecter, c'est envoyer en `POST` un identifiant et un mot de passe. Si c'est bon, le serveur renvoie un **cookie de session** que le navigateur présente aux requêtes suivantes pour rester connecté. En Python, un objet `Session` garde ce cookie automatiquement :

```python
import requests

s = requests.Session()
s.post("http://192.168.56.10/login", data={"username": "admin", "password": "secret"})
r = s.get("http://192.168.56.10/admin")    # la session porte le cookie
print(r.status_code)
```

### 2. Force brute d'un formulaire

On reprend la liste de mots de la partie 2, mais cette fois **en ligne**, contre le formulaire :

```python
import requests

url = "http://192.168.56.10/login"
with open("wordlist.txt", encoding="utf-8", errors="ignore") as f:
    for ligne in f:
        mot = ligne.strip()
        r = requests.post(url, data={"username": "admin", "password": mot})
        if "mot de passe incorrect" not in r.text.lower():   # critère à adapter
            print(f"[+] Trouvé : {mot}")
            break
```

Le critère de réussite dépend de l'application (message d'échec, redirection, code de statut) : on l'observe d'abord à la main. L'outil `hydra` (installé en partie 1) fait cela de façon industrielle.

Deux différences majeures avec le casseur hors ligne de la partie 2, et ce sont **les deux leviers de la défense** : ici, chaque essai part sur le réseau (donc **lent** et **visible**), et le serveur peut **refuser** après quelques tentatives. On y revient au § 5.

### 3. Injection : quand l'entrée devient du code

La faille web la plus célèbre vient d'une même erreur : mêler les **données** de l'utilisateur au **code** du programme. Si une application construit sa requête en collant la saisie :

```
SELECT * FROM users WHERE nom = 'SAISIE' AND mdp = '...'
```

alors saisir `' OR '1'='1` comme nom transforme la condition en « toujours vrai » : c'est l'**injection SQL**. Sur la cible du laboratoire, on la teste à la main dans un champ de connexion et on observe le contournement.

La même erreur avec du HTML donne le **script intersite** (XSS) : une saisie contenant `<script>…</script>` est renvoyée telle quelle et s'exécute chez les autres visiteurs.

> ⚠️ On n'injecte que dans l'application cible du laboratoire. Une injection réelle est une atteinte à un système et à ses données.

### 4. Fuzzing et Burp (démonstration)

**Fuzzer**, c'est bombarder une entrée de valeurs inattendues (très longues, spéciales, malformées) pour voir ce qui casse — un `500`, un message d'erreur bavard, un comportement anormal révèlent une faille.

**Burp Suite** est l'outil de référence pour cela : un intermédiaire qui se place entre le navigateur et le site, laisse **inspecter et modifier** chaque requête, et automatise l'envoi de variantes. On le voit ici **en démonstration** (interception d'une requête, puis envoi de variantes). Son extension en Python (*Black Hat Python*, ch. 6) va plus loin mais demande une installation lourde : on s'en tient à la démonstration.

### 5. Côté développeur : ce qu'on corrigera

Chaque attaque de cette partie désigne une correction, qu'on mettra en œuvre dans la partie Défense :

- **Force brute** → limiter le nombre d'essais (*rate limiting*), verrouiller le compte, ajouter un délai, un second facteur.
- **Injection SQL** → ne jamais coller la saisie dans la requête : des **requêtes paramétrées**.
- **XSS** → **échapper** toute donnée utilisateur avant de l'afficher.
- **Formulaires détournés** → un **jeton anti-rejeu** (CSRF) et une validation stricte des entrées côté serveur.

**Idée clé :** on n'a rien exploité qui ne se corrige en quelques lignes bien placées. Attaquer, pour un développeur, c'est apprendre où mettre ces lignes.

### Exercices

> **À vous 1.** Observez à la main une tentative de connexion ratée, puis réussie, sur la cible : qu'est-ce qui diffère dans la réponse (texte, code, redirection) ? Adaptez le critère de la force brute en conséquence.

> **À vous 2.** Lancez la force brute du formulaire avec une petite liste contenant le bon mot de passe. Combien de tentatives ont été nécessaires ? En quoi cela aurait-il échoué si le serveur verrouillait le compte au bout de trois essais ?

> **À vous 3.** Testez l'injection `' OR '1'='1` dans le champ de connexion de la cible. Décrivez ce qui se passe et, en une phrase, la requête paramétrée qui l'en empêcherait.

> **À vous 4.** Pour chacune des quatre corrections du § 5, retrouvez l'attaque qu'elle bloque, et dites où, dans une application, elle devrait être codée (côté client ou côté serveur).
