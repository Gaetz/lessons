---
layout: section
breadcrumb: Défense
---

# Partie 6 — Défense et CTF

<!--
Cette partie referme le module. Pendant cinq parties, on a suivi une intrusion
de bout en bout ; on rejoue maintenant chaque maillon de la kill chain pour le
casser. Trois séances : on corrige le code, on apprend à voir l'attaque, et on
conclut par un mini-CTF et un rapport d'audit. On retourne tout ce qu'on a
appris du côté du défenseur, en reprise défensive des parties 1 à 5.
-->

---
layout: statement
breadcrumb: Défense
---

# Le mini-CTF reste dans le labo

**⚠️ Le mini-CTF se déroule exclusivement sur les cibles du laboratoire, dans le périmètre de la charte signée en introduction.**

<!--
Les techniques d'attaque que le CTF mobilise restent soumises au même cadre
légal que dans tout le module. On le rappelle avant d'ouvrir la partie : rien
ne change au cadre posé en introduction.
-->

---
layout: section
breadcrumb: Défense
---

# Séance 1 — Durcir le code

<!--
À l'issue de cette séance, vous serez capable de : énoncer les trois principes
(défense en profondeur, moindre privilège, validation des entrées) ; protéger
une authentification contre la force brute ; écrire une requête SQL paramétrée
et échapper une sortie HTML ; expliquer le rôle d'un jeton anti-rejeu (CSRF).
-->

---
layout: default
breadcrumb: Défense
---

# Trois principes de sécurité

- **Défense en profondeur** — plusieurs barrières, pas une seule. Si l'une cède, les autres tiennent.
- **Moindre privilège** — chaque compte, service, composant ne reçoit que les droits nécessaires.
- **Valider les entrées** — toute donnée venue de l'utilisateur est suspecte, **côté serveur**.

<!--
Le moindre privilège, c'est revoir SUID et sudo de la partie 5. La validation
des entrées se fait côté serveur, jamais seulement côté client : le client est
sous le contrôle de l'attaquant. Ces trois principes structurent toute la
séance : chaque correction qui suit en est une application.
-->

---
layout: default
breadcrumb: Défense
---

# Contre la force brute : fermer les leviers

L'attaque de la partie 4 reposait sur des essais rapides et illimités.

- **Limiter le débit** (*rate limiting*) : pas plus de N essais par minute et par compte ou adresse.
- **Verrouiller** le compte après quelques échecs, avec un délai croissant.
- Proposer un **second facteur** (2FA).

<!--
On ferme les deux leviers de l'attaque : la vitesse et le nombre illimité
d'essais. Le rate limiting et le verrouillage cassent le débit ; le 2FA ajoute
une barrière même si le mot de passe tombe. Mais le cœur du problème est
ailleurs — c'est la diapo suivante.
-->

---
layout: default
breadcrumb: Défense
---

# Des empreintes salées et lentes

Le casseur de la partie 2 réussissait car l'empreinte était rapide à calculer.

```python
import hashlib, os

sel = os.urandom(16)                 # un sel différent par compte
empreinte = hashlib.pbkdf2_hmac(
    "sha256", "motdepasse".encode(), sel,
    200_000                          # itérations : calcul volontairement lent
)
# en production, préférer une bibliothèque dédiée : bcrypt ou argon2
```

<!--
Le sel, différent pour chaque compte, interdit les tables précalculées :
deux comptes avec le même mot de passe ont des empreintes différentes. La
lenteur rend le balayage d'une liste de mots inexploitable — ce qui prenait
des secondes prend des années. En production, on n'écrit pas ça à la main :
bcrypt ou argon2 font le travail correctement.
-->

---
layout: default
breadcrumb: Défense
---

# Contre l'injection SQL : requête paramétrée

La faille venait de données mêlées au code de la requête.

```python
# DANGEREUX : la saisie devient du code SQL
cur.execute(f"SELECT * FROM users WHERE nom = '{nom}'")

# SÛR : la saisie reste une donnée
cur.execute("SELECT * FROM users WHERE nom = ?", (nom,))
```

<!--
Règle absolue : ne jamais construire une requête par collage. On passe la
saisie comme paramètre. Avec la version paramétrée, saisir ' OR '1'='1 ne
change plus la requête : ce texte est cherché tel quel comme nom
d'utilisateur, et ne correspond à personne.
-->

---
layout: default
breadcrumb: Défense
---

# Contre le XSS : échapper la sortie

Le script intersite venait d'une saisie réaffichée telle quelle.

- On **échappe** toute donnée utilisateur avant de l'insérer dans une page.
- `<` devient `&lt;`, etc.
- Les moteurs de gabarits modernes le font **par défaut** — ne pas désactiver cette protection.

<!--
Le navigateur n'exécute plus le texte échappé comme du HTML : il l'affiche.
Les gabarits (templates) modernes échappent automatiquement ; le danger, c'est
de désactiver cette protection « parce que ça affiche des caractères bizarres ».
-->

---
layout: default
breadcrumb: Défense
---

# Contre le CSRF : un jeton anti-rejeu

Empêcher qu'un site tiers déclenche une action au nom d'un utilisateur connecté.

- Le serveur place dans chaque formulaire un **jeton** unique et imprévisible.
- Il le vérifie à la réception.
- Sans le bon jeton, l'action est **refusée**.

<!--
Un site tiers peut forger une requête vers notre application, mais il ne peut
pas deviner le jeton : il n'a pas accès au formulaire légitime. La requête
forgée arrive sans jeton valide et tombe.
-->

---
layout: statement
breadcrumb: Défense
---

# La sécurité se joue à quelques endroits précis

<!--
Idée clé : aucune de ces corrections n'est longue. La sécurité d'une
application se joue à quelques endroits précis — ceux que l'attaque nous a
appris à repérer. C'est la morale de la séance : connaître l'attaque, c'est
savoir où poser la défense.
-->

---
layout: default
breadcrumb: Défense
---

# À vous

- Rejouez la force brute de la partie 4 contre une cible qui **verrouille** après trois échecs : combien de mots testés ?
- Écrivez les deux versions (collage et paramétrée) d'une requête de connexion `sqlite3`, et montrez que `' OR '1'='1` ne contourne que la première.
- Pour les cinq attaques de la partie 4, nommez la **correction** de cette séance et sa place dans le code.

<!--
À vous 1 : observer concrètement l'effet du verrouillage sur le nombre de
tentatives possibles. À vous 2 : la démonstration sqlite3 de la requête
paramétrée. À vous 3 : relier chaque attaque vue à sa correction, c'est la
synthèse de la séance.
-->

---
layout: section
breadcrumb: Défense
---

# Séance 2 — Détecter l'intrusion

<!--
À l'issue de cette séance, vous serez capable de : analyser des journaux en
Python pour repérer une force brute ; automatiser le bannissement avec
fail2ban ; détecter un empoisonnement ARP sur le réseau.
-->

---
layout: default
breadcrumb: Défense
---

# Un mini-détecteur de force brute

On automatise en Python le réflexe `grep`/`awk` de la partie 1.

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

<!--
En partie 1, on repérait une force brute SSH à la main avec grep, awk et sort.
On réutilise ici tout ce qu'on sait en Python : fichiers, dictionnaires,
expressions régulières. Sur Ubuntu, les événements SSH sont dans
/var/log/auth.log ou lisibles via journalctl -u ssh, qu'on peut passer en
entrée du même traitement. On vient d'écrire un détecteur d'intrusion minimal :
c'est l'idée des outils professionnels, en plus simple.
-->

---
layout: default
breadcrumb: Défense
---

# Automatiser la réponse : fail2ban

`fail2ban` surveille les journaux et **bannit** une adresse qui échoue trop souvent.

```bash
sudo apt install fail2ban
sudo systemctl enable --now fail2ban      # (revoir systemctl, partie 1)
sudo fail2ban-client status sshd          # voir les adresses bannies
```

<!--
fail2ban ajoute l'adresse fautive au pare-feu pour un temps donné. C'est la
version outillée de notre script : détecter, puis agir, sans intervention
humaine. On relie au systemctl de la partie 1 pour l'activation du service.
-->

---
layout: default
breadcrumb: Défense
---

# Détecter l'empoisonnement ARP

Signe révélateur : **l'adresse MAC de la passerelle change**.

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
        print("ALERTE : la MAC de la passerelle a changé — empoisonnement ARP")
    time.sleep(5)
```

<!--
L'attaque de la partie 3 faisait passer le trafic de la victime par
l'attaquant en mentant sur l'adresse MAC de la passerelle. On surveille la
table des voisins (revoir ip neigh). Une MAC de passerelle qui change du jour
au lendemain est, presque toujours, une attaque de l'homme du milieu. Même
logique pour les scans (beaucoup de connexions refusées en peu de temps) et le
trafic suspect.
-->

---
layout: default
breadcrumb: Défense
---

# À vous

- Lancez le détecteur de force brute sur un journal, et réglez le seuil pour ne signaler que les vraies attaques.
- Installez `fail2ban`, provoquez des échecs SSH depuis une autre VM, vérifiez avec `fail2ban-client status sshd`.
- **En binôme** : l'un lance l'empoisonnement ARP de la partie 3, l'autre le détecteur du § 3. Au bout de combien de temps ?

<!--
À vous 1 : régler le seuil sur un journal fourni ou le sien après des
tentatives SSH ratées en labo. À vous 2 : vérifier le bannissement
automatique. À vous 3 en binôme : vérifier que l'alerte se déclenche
effectivement, et mesurer le délai de détection.
-->

---
layout: section
breadcrumb: Défense
---

# Séance 3 — Le CTF, le rapport, et la suite

<!--
À l'issue de cette séance, vous serez capable de : mener une intrusion complète
sur une cible d'entraînement ; rédiger un rapport d'audit structuré ; situer ce
qui vient après ce module.
-->

---
layout: default
breadcrumb: Défense
---

# Le mini-CTF : un jeu de piste

Un **CTF** (*capture the flag*) cache des **drapeaux** — de courts textes secrets — sur une cible.

- Chaque drapeau récompense une étape d'intrusion réussie.
- La cible est le système d'information du **studio de VFX fictif**, fil rouge du module.

<!--
On retrouve le studio de VFX fictif qui sert de fil rouge depuis
l'introduction. Chaque drapeau prouve qu'une étape a été franchie.

TODO (enseignant) : préparer la cible du CTF (machine ou conteneur vulnérable
avec drapeaux placés par étape), la grille de score, et une version « corrigée »
de la cible pour la reprise défensive. Prévoir deux séances si le groupe est
débutant.
-->

---
layout: default
breadcrumb: Défense
---

# Le parcours suit la kill chain

1. **Reconnaissance** — cartographier la cible (parties 1 et 3)
2. **Accès** — forcer une authentification ou exploiter le web (parties 2 et 4)
3. **Élévation** — passer root ou administrateur (partie 5)
4. **Butin** — récupérer le drapeau final

<!--
Le CTF rejoue la kill chain vue tout au long du module, dans l'ordre. C'est la
synthèse pratique : chaque étape mobilise les outils d'une partie précédente, et
l'étudiant note d'où vient chaque technique.
-->

---
layout: default
breadcrumb: Défense
---

# Le rapport d'audit : le vrai livrable

Une intrusion autorisée se conclut par un **rapport** — c'est lui qui a de la valeur, pas l'exploit.

- **Résumé pour les décideurs** : sans jargon, ce qui a été trouvé et le risque.
- **Méthodologie** : périmètre, dates, ce qui a été testé.
- **Constats** classés par **gravité** : faille, preuve, impact, et la **correction** recommandée.
- **Conclusion** : la posture générale et les priorités.

<!--
Dans le métier, savoir écrire ce rapport est une compétence attendue autant que
savoir attaquer. Les corrections recommandées sont celles de la séance 1. On le
relie à la charte de l'introduction : cadrer, puis rendre compte.
-->

---
layout: default
breadcrumb: Défense
---

# La suite : un pont vers l'administration

Ce module était une **introduction**. Il manque surtout le socle de l'**administration système**.

- Gérer les utilisateurs et les services dans la durée, sauvegarder.
- Comprendre le **noyau** Linux et ses modules.
- Ces modules qu'un attaquant détourne (*rootkits*) et qu'un administrateur doit savoir surveiller.

<!--
C'est l'objet du cours suivant. La connaissance du noyau et de ses modules est
le point de contact entre l'attaque avancée (rootkits) et la défense
(surveillance) : c'est la marche suivante, logique, après cette introduction.
-->

---
layout: statement
breadcrumb: Défense
---

# « Comment attaquerait-on ceci ? »

<!--
Mot de la fin : on a appris à attaquer pour apprendre à défendre. La meilleure
défense n'est pas un outil, c'est une habitude de pensée — se demander, devant
chaque ligne de code et chaque machine, comment on l'attaquerait. C'est ce
qu'on emporte du module, bien au-delà des outils précis.
-->

---
layout: default
breadcrumb: Défense
---

# À vous

- **Le CTF** : menez l'intrusion complète sur la cible du labo, capturez les drapeaux, notez l'outil et la partie d'origine à chaque étape.
- **Le rapport** : rédigez l'audit du CTF, au moins trois constats classés par gravité avec leur correction.
- Appliquez réellement une correction (séance 1) sur la cible « corrigée » et vérifiez que l'attaque ne passe plus.

<!--
À vous 1 : l'intrusion complète, synthèse de tout le module, en traçant
l'origine de chaque technique. À vous 2 : le rapport selon la structure du § 2.
À vous 3 : boucler la boucle attaque/défense en vérifiant qu'une correction
appliquée bloque effectivement l'attaque.
-->
