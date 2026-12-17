# Partie 6 — Défense et CTF

> **Module :** Introduction à la cybersécurité — Linux et Python
> **Sources :** reprise défensive des parties 1 à 5 ; *Linux Basics for Hackers* (OccupyTheWeb, 2025), chapitres 11 et 15
> **Objectif :** retourner tout ce qu'on a appris du côté du défenseur. Durcir le code attaqué en partie 4, détecter en Python les intrusions montées en parties 3 et 5, puis prouver ses acquis dans un exercice complet.

Cette partie **referme le module**. Pendant cinq parties, on a suivi une intrusion de bout en bout ; on rejoue maintenant chaque maillon de la kill chain pour le casser. Trois séances : on corrige le code, on apprend à voir l'attaque, et on conclut par un mini-CTF et un rapport d'audit. Exercices « À vous » en fin de séance.

> ⚠️ Le mini-CTF se déroule **exclusivement** sur les cibles du laboratoire, dans le périmètre de la charte signée en introduction. Les techniques d'attaque qu'il mobilise restent soumises au même cadre légal que dans tout le module.

---

## Séance 1 — Durcir le code

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- énoncer les trois principes : défense en profondeur, moindre privilège, validation des entrées ;
- protéger une authentification contre la force brute ;
- écrire une requête SQL paramétrée et échapper une sortie HTML ;
- expliquer le rôle d'un jeton anti-rejeu (CSRF).

### 1. Trois principes

- **Défense en profondeur** : plusieurs barrières, pas une seule. Si l'une cède, les autres tiennent.
- **Moindre privilège** : chaque compte, service, composant ne reçoit que les droits nécessaires (revoir SUID et `sudo`, partie 5).
- **Valider les entrées** : toute donnée venue de l'utilisateur est suspecte **côté serveur**, jamais seulement côté client.

### 2. Contre la force brute

L'attaque de la partie 4 reposait sur des essais rapides et illimités. On ferme les deux leviers :

- **limiter le débit** (*rate limiting*) : pas plus de N essais par minute et par compte ou adresse ;
- **verrouiller** le compte après quelques échecs, ajouter un délai croissant ;
- proposer un **second facteur** (2FA) ;
- surtout, stocker les mots de passe en **empreintes salées et lentes**. Le casseur de la partie 2 réussissait parce que l'empreinte était rapide à calculer. On la rend lente et unique :

```python
import hashlib, os

sel = os.urandom(16)                     # un sel différent par compte
empreinte = hashlib.pbkdf2_hmac(
    "sha256", "motdepasse".encode(), sel,
    200_000                              # des itérations : calcul volontairement lent
)
# en production, préférer une bibliothèque dédiée : bcrypt ou argon2
```

Le **sel** (différent pour chaque compte) interdit les tables précalculées ; la **lenteur** rend le balayage d'une liste de mots inexploitable.

### 3. Contre l'injection SQL : requêtes paramétrées

La faille venait de données mêlées au code de la requête. La correction est une règle absolue : **ne jamais construire une requête par collage**. On passe la saisie comme **paramètre** :

```python
# DANGEREUX : la saisie devient du code SQL
cur.execute(f"SELECT * FROM users WHERE nom = '{nom}'")

# SÛR : la saisie reste une donnée
cur.execute("SELECT * FROM users WHERE nom = ?", (nom,))
```

Avec la version paramétrée, saisir `' OR '1'='1` ne change plus la requête : ce texte est cherché tel quel comme nom d'utilisateur, et ne correspond à personne.

### 4. Contre le XSS : échapper la sortie

Le script intersite venait d'une saisie réaffichée telle quelle. On **échappe** toute donnée utilisateur avant de l'insérer dans une page : `<` devient `&lt;`, etc. Les moteurs de gabarits modernes le font par défaut — à condition de ne pas désactiver cette protection.

### 5. Contre le CSRF : un jeton anti-rejeu

Pour empêcher qu'un site tiers déclenche une action au nom d'un utilisateur connecté, le serveur place dans chaque formulaire un **jeton** unique et imprévisible, qu'il vérifie à la réception. Sans le bon jeton, l'action est refusée.

**Idée clé :** aucune de ces corrections n'est longue. La sécurité d'une application se joue à quelques endroits précis — ceux que l'attaque nous a appris à repérer.

### Exercices

> **À vous 1.** Reprenez la force brute de la partie 4 contre une version de la cible qui verrouille le compte après trois échecs. Que se passe-t-il ? Combien de mots pouvez-vous encore tester ?

> **À vous 2.** Écrivez les deux versions (collage et paramétrée) d'une requête de connexion en `sqlite3`, et montrez que `' OR '1'='1` ne contourne que la première.

> **À vous 3.** Pour chacune des cinq attaques de la partie 4, nommez la correction de cette séance et dites à quel endroit du code elle se place.

---

## Séance 2 — Détecter l'intrusion

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- analyser des journaux en Python pour repérer une force brute ;
- automatiser le bannissement avec fail2ban ;
- détecter un empoisonnement ARP sur le réseau.

### 1. Un mini-détecteur de force brute en Python

En partie 1, on repérait une force brute SSH à la main avec `grep`, `awk` et `sort` — par exemple un premier tri rapide `grep "Failed password" /var/log/auth.log | awk '{print $(NF-3)}' | sort | uniq -c | sort -rn`. On **automatise** maintenant ce réflexe, en réutilisant tout ce qu'on sait en Python (fichiers, dictionnaires, expressions régulières) :

```python
import re, collections

echecs = collections.Counter()
with open("/var/log/auth.log", encoding="utf-8", errors="ignore") as f:
    for ligne in f:
        if "Failed password" in ligne:
            m = re.search(r"from ([\d.]+)", ligne)
            if m:
                echecs[m.group(1)] += 1

for ip, n in echecs.most_common(5):
    if n > 20:                       # seuil d'alerte (à régler)
        print(f"ALERTE : {n} échecs depuis {ip}")
```

Sur Ubuntu, selon la configuration, les événements SSH sont dans `/var/log/auth.log` ou lisibles via `journalctl -u ssh` (qu'on peut passer en entrée du même traitement). On vient d'écrire un **détecteur d'intrusion** minimal : c'est l'idée des outils professionnels, en plus simple.

### 2. Automatiser la réponse : fail2ban

`fail2ban` surveille les journaux et **bannit** automatiquement une adresse qui échoue trop souvent, en l'ajoutant au pare-feu pour un temps donné.

```bash
sudo apt install fail2ban
sudo systemctl enable --now fail2ban      # (revoir systemctl, partie 1)
sudo fail2ban-client status sshd          # voir les adresses bannies
```

C'est la version outillée de notre script : détecter, puis agir, sans intervention humaine.

### 3. Détecter l'empoisonnement ARP

L'attaque de la partie 3 faisait passer le trafic de la victime par l'attaquant en mentant sur l'adresse MAC de la passerelle. Le signe révélateur : **l'adresse MAC de la passerelle change**. On surveille la table des voisins (revoir `ip neigh`) :

```python
import subprocess, time

def mac_passerelle(ip_passerelle):
    sortie = subprocess.run(["ip", "neigh"], capture_output=True, text=True).stdout
    for ligne in sortie.splitlines():
        if ligne.startswith(ip_passerelle):
            return ligne.split()[-2]      # l'adresse MAC
    return None

reference = mac_passerelle("192.168.56.1")
while True:
    if mac_passerelle("192.168.56.1") != reference:
        print("ALERTE : la MAC de la passerelle a changé — empoisonnement ARP probable")
    time.sleep(5)
```

Une MAC de passerelle qui change du jour au lendemain est, presque toujours, une attaque de l'homme du milieu. Même logique pour les **scans** (beaucoup de connexions refusées en peu de temps) et le trafic suspect.

### Exercices

> **À vous 1.** Lancez le détecteur de force brute sur un journal fourni (ou le vôtre, après des tentatives SSH ratées en labo). Réglez le seuil pour qu'il ne signale que les vraies attaques.

> **À vous 2.** Installez `fail2ban`, provoquez plusieurs échecs SSH depuis une autre VM, et vérifiez le bannissement avec `fail2ban-client status sshd`.

> **À vous 3 — en binôme.** L'un lance l'empoisonnement ARP de la partie 3, l'autre fait tourner le détecteur du § 3. L'alerte se déclenche-t-elle ? Au bout de combien de temps ?

---

## Séance 3 — Le CTF, le rapport, et la suite

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- mener une intrusion complète sur une cible d'entraînement ;
- rédiger un rapport d'audit structuré ;
- situer ce qui vient après ce module.

### 1. Le mini-CTF

Un **CTF** (*capture the flag*) est un jeu de piste : des **drapeaux** (de courts textes secrets) sont cachés sur une cible, et chacun récompense une étape d'intrusion réussie. La cible est le système d'information du **studio de VFX fictif** qui sert de fil rouge depuis l'introduction.

Le parcours suit la kill chain vue tout au long du module :

1. **Reconnaissance** — cartographier la cible (parties 1 et 3) ;
2. **Accès** — forcer une authentification ou exploiter le web (parties 2 et 4) ;
3. **Élévation** — passer root ou administrateur (partie 5) ;
4. **Butin** — récupérer le drapeau final.

<!--
TODO (enseignant) : préparer la cible du CTF (machine ou conteneur vulnérable avec
drapeaux placés par étape), la grille de score, et une version « corrigée » de la
cible pour la reprise défensive. Prévoir deux séances si le groupe est débutant.
-->

### 2. Le rapport d'audit

Dans le métier, une intrusion autorisée se conclut par un **rapport** — c'est le livrable qui a de la valeur, pas l'exploit. On adopte la structure professionnelle :

- **Résumé pour les décideurs** : en quelques lignes, sans jargon, ce qui a été trouvé et le risque.
- **Méthodologie** : le périmètre, les dates, ce qui a été testé.
- **Constats**, classés par **gravité** : pour chacun, la faille, la preuve, l'impact, et surtout la **correction** recommandée (celles de la séance 1).
- **Conclusion** : la posture générale et les priorités.

Savoir écrire ce rapport est une **compétence attendue** autant que savoir attaquer. On le relie à la charte de l'introduction : cadrer, puis rendre compte.

### 3. La suite : un pont vers l'administration

Ce module était une **introduction**. Pour aller plus loin, il manque surtout le socle de l'**administration système**, qui fera l'objet du cours suivant : gérer les utilisateurs et les services dans la durée, sauvegarder, et comprendre le **noyau** Linux et ses modules (*Linux Basics for Hackers*, ch. 15) — ces modules qu'un attaquant avancé détourne (*rootkits*) et qu'un administrateur doit savoir surveiller. C'est la marche suivante.

**Mot de la fin :** on a appris à attaquer pour apprendre à défendre. La meilleure défense n'est pas un outil, c'est une habitude de pensée — se demander, devant chaque ligne de code et chaque machine, « comment attaquerait-on ceci ? ».

### Exercices

> **À vous 1 — le CTF.** Menez l'intrusion complète sur la cible du laboratoire et capturez les drapeaux. Notez, à chaque étape, l'outil employé et la partie du module d'où il vient.

> **À vous 2 — le rapport.** Rédigez le rapport d'audit du CTF selon la structure du § 2. Classez au moins trois constats par gravité, avec leur correction.

> **À vous 3.** Reprenez un constat de votre rapport et appliquez réellement sa correction (séance 1) sur la cible « corrigée ». Vérifiez que l'attaque ne passe plus.
