---
theme: ../../theme-ndp
title: Introduction à la cybersécurité — Linux et Python
info: "Y1 — 05-intro-cybersecurite. Sécurité offensive pour débutants : cadre, Linux et Python."
layout: cover
class: text-left
mdc: true
---

# Cybersécurité

## Poser le cadre : éthique, loi, et le labo

Y1 &mdash; Notre-Dame Providence &times; ARTFX

<!--
Première séance d'un module de 24 séances. On y apprend à attaquer pour
comprendre comment défendre. Avant de toucher au moindre outil, trois choses :
ce qui sépare un professionnel d'un délinquant (l'autorisation), ce que dit
la loi française, et le terrain de jeu — un réseau isolé où tout est permis
parce que rien n'en sort. On a déjà vu l'ingénierie sociale en cours 02 ;
ici on passe à la technique.
-->

---
layout: statement
breadcrumb: Le cadre
---

# On attaque pour apprendre à défendre

<!--
Le fil rouge de tout le module. Chaque attaque qu'on monte, on la rejoue
ensuite côté défense : on casse une authentification, puis on écrit le code
qui la protège. Pour un développeur, savoir comment on l'attaque est la seule
façon sérieuse d'écrire du code qui tient.
-->

---
layout: section
breadcrumb: Le cadre
---

# La carte du module

---
layout: default
breadcrumb: Le cadre
---

# Où l'on va, en sept temps

- **Le cadre** — éthique, loi, labo *(ici)*
- **Linux** — le terrain : shell, fichiers, processus, Bash
- **Python** — l'outil, depuis zéro
- **Reconnaissance** — réseau, sniffer, Scapy, Wi-Fi
- **Attaque applicative** — le web, côté développeur
- **Post-exploitation** — trojan, exfiltration, élévation de privilèges
- **Défense & CTF** — durcir le code, détecter, puis un exercice complet

<!--
Sept decks. La progression suit une intrusion réelle, du repérage jusqu'à la
sortie des données, puis on retourne la perspective vers la défense. On
construit tous nos outils nous-mêmes en Python : pas de boîte noire.
-->

---
layout: section
breadcrumb: Éthique
---

# L'éthique

---
layout: default
breadcrumb: Éthique
---

# Chapeau blanc, gris, noir

- **Blanc** — agit sur autorisation, pour corriger. C'est le métier.
- **Noir** — agit sans autorisation, pour son profit. C'est le délit.
- **Gris** — entre les deux : trouve une faille sans mandat, même sans
  intention de nuire. Déjà hors-la-loi en France.

Ce qui vous range dans une case, ce n'est pas la technique : c'est
**l'autorisation**.

<!--
La même commande nmap est un travail payé ou trois ans de prison selon une
seule chose : avez-vous le droit de la lancer sur cette cible. On insiste :
« je voulais juste tester » ou « je n'ai rien cassé » ne sont pas une défense.
-->

---
layout: default
breadcrumb: Éthique
---

# Trouver une faille ailleurs ?

La **divulgation responsable** : on prévient en privé le responsable du
système, on lui laisse le temps de corriger, on ne publie rien avant.

- Beaucoup d'entreprises ouvrent un programme de *bug bounty* : une
  autorisation écrite, avec un périmètre précis.
- Hors de ce cadre, même « pour aider », c'est une infraction.

<!--
Message pour les étudiants tentés de tester un site dans la nature : la seule
porte légale est un programme de bug bounty ou un mandat écrit. On citera
des plateformes (YesWeHack, HackerOne) sans entrer dans le détail ici.
-->

---
layout: section
breadcrumb: La loi
---

# La loi française

---
layout: default
breadcrumb: La loi
---

# Les atteintes aux systèmes (STAD)

Code pénal, articles **323-1 à 323-7** — loi Godfrain, 1988, plusieurs
fois révisée.

| Acte | Article |
|---|---|
| Accéder ou se maintenir frauduleusement dans un système | 323-1 |
| Entraver ou fausser le fonctionnement d'un système | 323-2 |
| Modifier, supprimer, introduire des données | 323-3 |
| Détenir ou diffuser un outil conçu pour ces attaques | 323-3-1 |
| La **tentative** est punie comme l'acte | 323-7 |

<!--
STAD = système de traitement automatisé de données : un serveur, un site, un
réseau, un objet connecté. La tentative compte autant que le fait : lancer un
scanner contre une cible non autorisée suffit.
TODO : confirmer les peines à jour sur Légifrance avant le cours — accès
frauduleux de l'ordre de 3 ans et 100 000 €, et jusqu'à 5 ans et 150 000 €
quand il y a atteinte aux données ou au fonctionnement. Les montants ont été
relevés plusieurs fois ; ne pas citer de mémoire en salle.
-->

---
layout: default
breadcrumb: La loi
---

# L'outil 323-3-1, et nous

Écrire ou détenir un outil d'attaque est visé par l'article **323-3-1**…
sauf **motif légitime** : la recherche, l'enseignement, la sécurité.

- Nos scripts (scanner, sniffer, trojan) relèvent de ce motif : un cours,
  un labo fermé, aucune cible réelle.
- Hors de ce cadre, le même code change de nature.

<!--
On rassure et on responsabilise d'un même geste : oui, on va écrire un cheval
de Troie et un keylogger ; c'est légal parce que c'est pédagogique et confiné.
Sortir ce code du labo, c'est sortir du motif légitime.
-->

---
layout: default
breadcrumb: La loi
---

# Et les données personnelles

Si une attaque touche des données personnelles (identifiants, e-mails,
photos), le **RGPD** s'ajoute au Code pénal.

Dans le labo, toutes les données sont **fictives** : comptes jouets,
e-mails inventés. On n'exerce jamais sur des vraies.

<!--
Lien avec le cours 02 (ingénierie sociale) : on y a déjà parlé de données
personnelles. Rappel simple : on ne récolte, ne stocke, ne teste jamais sur
des données réelles de camarades ou de tiers.
-->

---
layout: section
breadcrumb: La méthode
---

# La kill chain

---
layout: default
breadcrumb: La méthode
---

# Une intrusion a des étapes

Le modèle de la *kill chain* (Lockheed Martin) décompose une attaque :

1. **Reconnaissance** — repérer la cible
2. **Armement** — préparer l'outil
3. **Livraison** — l'amener à la cible
4. **Exploitation** — déclencher la faille
5. **Installation** — s'implanter
6. **Commande & contrôle** — piloter à distance
7. **Actions** — le but : voler, détruire

<!--
C'est la colonne vertébrale du module : nos decks suivent ces étapes dans
l'ordre. On mentionne que le référentiel moderne est MITRE ATT&CK, plus fin,
qu'on croisera plus tard ; la kill chain suffit comme carte mentale de départ.
-->

---
layout: default
breadcrumb: La méthode
---

# Casser la chaîne, c'est défendre

Chaque maillon est une occasion de détecter et d'arrêter l'attaque.

- L'attaquant doit réussir **toutes** les étapes.
- Le défenseur n'a besoin d'en casser **qu'une**.

C'est pour ça qu'on apprend l'attaque maillon par maillon : pour savoir
où poser la défense.

<!--
Idée clé à faire passer : l'asymétrie joue en faveur du défenseur une fois
qu'il connaît la chaîne. Le dernier deck (Défense) revient sur chaque maillon
vu pendant le module.
-->

---
layout: section
breadcrumb: Le labo
---

# Le laboratoire

---
layout: split
breadcrumb: Le labo
---

# Un réseau à part

- Un **réseau dédié au BTS**, isolé : rien ne sort vers Internet ni vers
  le réseau de l'établissement.
- Donc tout y est permis — y compris ce qui casse.
- On travaille sur des **instantanés** (snapshots) : on remet la machine
  à neuf en un clic après une attaque destructrice.

::right::

**La règle d'or**

Un outil ne vise **jamais** une adresse hors du labo.

Pas de « vite fait sur un vrai site ».

<!--
On explique concrètement la topologie en salle : réseau en hôte seul /
réseau interne du virtualiseur, pas de carte NAT active pendant les TP.
L'isolement est ce qui rend le reste du cours légal et sans danger.
TODO : adapter au virtualiseur installé en salle (VirtualBox / VMware /
Proxmox) et noter le nom exact du réseau isolé.
-->

---
layout: default
breadcrumb: Le labo
---

# Les machines

- **Attaquant** — une VM **Ubuntu** (pas Kali : on installe nos outils nous-mêmes)
- **Cible Linux** — une VM volontairement vulnérable (type Metasploitable)
- **Cible web** — une application vulnérable en conteneur (type Juice Shop / DVWA)
- **Cible Windows** — une VM jetable, pour la post-exploitation
- **Wi-Fi dédié** — un point d'accès à nous, pour le TP sans fil

<!--
Pourquoi Ubuntu et pas Kali : les livres supposent Kali, où tout est
préinstallé. En installant chaque outil (séance apt), les étudiants
comprennent ce qu'ils lancent. Les cibles sont des bacs à sable connus,
conçus pour être attaqués en apprentissage.
TODO : figer les versions/images retenues en salle avant la rentrée.
-->

---
layout: default
breadcrumb: Le labo
---

# Les règles du labo

- Tout reste **hors ligne**, sur le réseau dédié.
- **Instantané avant** chaque TP destructeur, restauration après.
- Aucune **donnée réelle** : comptes et contenus fictifs.
- Les outils et comptes rendus restent **dans le périmètre** du cours.

<!--
Ces quatre règles tiennent lieu de « règles d'engagement » (rules of
engagement) d'une mission réelle, en version pédagogique. On les relie au
monde pro : un pentesteur signe exactement ce genre de document.
-->

---
layout: default
breadcrumb: Le labo
---

# La charte

Avant le premier outil, chacun **signe une charte** : le périmètre
autorisé, les règles ci-dessus, l'engagement à ne rien faire hors labo.

Ce n'est pas une formalité : savoir **cadrer une mission par écrit** est
une compétence attendue d'un professionnel.

<!--
La charte est le pendant pédagogique du contrat de pentest / de
l'autorisation écrite. On la fait signer en séance. Elle protège l'étudiant,
l'établissement, et formalise une vraie compétence métier.
TODO : rédiger la charte (document à part, à faire signer) ; une fiche sur le
modèle des fiches du cours 02.
-->

---
layout: statement
breadcrumb: Le labo
---

# À vous : monter votre VM Ubuntu

<!--
Fin de séance, les mains sur le clavier : installer la VM Ubuntu attaquante,
la rattacher au réseau isolé, prendre un premier instantané « machine neuve ».
La séance suivante ouvre le terrain Linux avec le shell.
TODO : préparer la fiche d'installation pas à pas (ISO, réseau, snapshot) pour
accompagner cette diapo.
-->

---
src: ./slides/01-decouvrir-linux.md
---

---
src: ./slides/02-programmer-en-python.md
---

---
src: ./slides/03-reconnaissance.md
---

---
src: ./slides/04-attaque-web.md
---

---
src: ./slides/05-post-exploitation.md
---

---
src: ./slides/06-defense-ctf.md
---
