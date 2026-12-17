# Introduction — éthique, loi et laboratoire

> **Module :** Cybersécurité — sécurité offensive
> **Sources principales :** *Linux Basics for Hackers* (OccupyTheWeb, 2025) et *Black Hat Python*, 2ᵉ édition (Seitz & Arnold, 2021)
> **Objectif :** avant de toucher au moindre outil, comprendre ce qui sépare un professionnel d'un délinquant, ce que dit la loi française, et le terrain sur lequel on va travailler.

---

## Objectifs pédagogiques

À l'issue de ce cours, vous serez capable de :

- expliquer pourquoi on apprend l'attaque pour mieux défendre ;
- distinguer les postures éthiques (chapeau blanc, gris, noir) et nommer le seul critère qui les sépare : l'autorisation ;
- citer les principales infractions du Code pénal relatives aux systèmes d'information ;
- décrire les étapes d'une intrusion avec le modèle de la *kill chain* ;
- décrire le laboratoire, ses règles, et expliquer pourquoi son isolement rend le reste du module légal et sans danger.

> ⚠️ **Cadre éthique et légal.** Tout ce que ce module vous apprend sert à **défendre** un système d'information. Les techniques offensives ne s'exercent que dans le laboratoire isolé du BTS, sur des cibles prévues pour cela. Hors de ce cadre, les mêmes actes constituent des délits (accès frauduleux à un STAD, atteinte aux données — Code pénal art. 323-1 et suivants). Nul mandat, nulle action.

---

## 1. Pourquoi apprendre l'attaque

### 1.1 Attaquer pour défendre

On n'écrit pas du code sûr en récitant des règles. On l'écrit quand on a vu, de ses propres mains, comment une authentification se contourne, comment un mot de passe se casse, comment une donnée s'exfiltre. **Le fil rouge de tout le module est là :** chaque attaque qu'on monte, on la rejoue ensuite côté défense.

On cassera une authentification par formulaire, puis on écrira le code qui la protège (limitation du nombre d'essais, verrouillage du compte, jeton anti-rejeu). On montera un cheval de Troie, puis le script qui le détecte dans les journaux. Pour un développeur du BTS SIO SLAM, c'est la seule façon sérieuse de comprendre ce qu'on lui demandera plus tard : livrer des applications qui tiennent.

**Idée clé :** l'attaque n'est pas le but. C'est l'outil le plus efficace pour comprendre la défense.

### 1.2 La carte du module

Le module suit le déroulement d'une intrusion réelle, du premier repérage jusqu'à la sortie des données, puis retourne la perspective vers la défense. Une introduction et six parties :

| | Ce qu'on y fait |
|---|---|
| **Introduction** | Éthique, loi, laboratoire *(ce cours)* |
| **Partie 1 — Découvrir Linux** | Le terrain : shell, fichiers, droits, processus, Bash |
| **Partie 2 — Programmer en Python** | L'outil, construit depuis zéro |
| **Partie 3 — Reconnaissance** | Explorer un réseau : sniffer, Scapy, Wi-Fi |
| **Partie 4 — Attaquer le web** | Le web, vu côté développeur |
| **Partie 5 — Post-exploitation** | Cheval de Troie, exfiltration, élévation de privilèges |
| **Partie 6 — Défense & CTF** | Durcir le code, détecter, puis un exercice complet |

On construit tous nos outils nous-mêmes, en Python. Pas de boîte noire : un scanner, un sniffer, un cheval de Troie de quelques dizaines de lignes qu'on comprend ligne à ligne valent mieux qu'un logiciel tout fait qu'on subit.

---

## 2. L'éthique du hacker

### 2.1 Chapeau blanc, gris, noir

Le mot *hacker* désigne d'abord quelqu'un qui comprend un système assez profondément pour le détourner de son usage prévu. Ce talent est neutre ; c'est son emploi qui compte. On distingue trois postures par une image ancienne (le chapeau du héros ou du bandit dans les westerns) :

- **Chapeau blanc** — agit **sur autorisation**, pour corriger. C'est le métier : audit, test d'intrusion, équipe de défense.
- **Chapeau noir** — agit **sans autorisation**, pour son profit ou pour nuire. C'est le délit.
- **Chapeau gris** — entre les deux : cherche (et parfois révèle) une faille sans mandat, même sans intention de nuire. En France, c'est déjà hors-la-loi.

### 2.2 L'autorisation, seul critère

La même commande, le même script, lancés sur la même machine, sont **soit un travail payé, soit une infraction**. Ce qui fait basculer, ce n'est pas la technique : c'est la réponse à une seule question.

> **Ai-je le droit, par écrit, d'agir sur cette cible ?**

« Je voulais juste tester », « je n'ai rien cassé », « la faille était évidente » ne sont pas des défenses. L'accès non autorisé est constitué même sans dommage, et même s'il n'aboutit pas (voir § 3).

### 2.3 La divulgation responsable

Que faire si vous découvrez une faille ailleurs, par hasard ? La règle professionnelle est la **divulgation responsable** : on prévient en privé le responsable du système, on lui laisse un délai raisonnable pour corriger, et on ne publie rien avant.

Beaucoup d'organisations ouvrent un **programme de *bug bounty*** : une autorisation écrite, avec un périmètre précis et parfois une récompense, qui légalise la recherche de failles sur leurs systèmes. C'est la seule porte d'entrée légale pour s'exercer « dans la nature ». Hors d'un tel programme ou d'un mandat, tester un système tiers — même « pour aider » — reste une infraction.

---

## 3. La loi française

### 3.1 Les STAD et la loi Godfrain

Le droit pénal protège les **systèmes de traitement automatisé de données** (STAD) : un serveur, un site web, un réseau, un téléphone, un objet connecté — tout dispositif qui traite de l'information de façon automatisée. Le socle est la **loi Godfrain de 1988**, intégrée au Code pénal aux articles **323-1 à 323-7** et révisée plusieurs fois depuis.

### 3.2 Les principales infractions

| Acte réprimé | Article |
|---|---|
| Accéder ou se maintenir frauduleusement dans tout ou partie d'un STAD | 323-1 |
| Entraver ou fausser le fonctionnement d'un STAD | 323-2 |
| Introduire, modifier, supprimer frauduleusement des données | 323-3 |
| Détenir, offrir ou diffuser un outil conçu pour commettre ces infractions | 323-3-1 |
| La **tentative** est punie des mêmes peines que l'infraction | 323-7 |

Deux points méritent l'attention d'un futur professionnel. D'abord, le **maintien** frauduleux est puni au même titre que l'accès : rester dans un système où l'on est entré par erreur est déjà une infraction. Ensuite, la **tentative** compte autant que l'acte : lancer un simple scan de ports contre une cible qu'on n'a pas le droit de toucher suffit à engager sa responsabilité.

Ces infractions sont des délits, passibles de plusieurs années d'emprisonnement et de fortes amendes, aggravés lorsqu'ils visent un système de l'État ou qu'ils causent un dommage.

<!--
TODO (enseignant) : confirmer les peines à jour sur Légifrance avant le cours.
À titre indicatif et à vérifier : accès/maintien frauduleux de l'ordre de
3 ans d'emprisonnement et 100 000 € d'amende (323-1), porté à 5 ans et
150 000 € en cas d'atteinte aux données ou au fonctionnement ; entrave (323-2)
et atteinte aux données (323-3) de l'ordre de 5 ans et 150 000 €, avec
circonstances aggravantes pour les systèmes de l'État. Les montants ont été
relevés à plusieurs reprises : ne pas les citer de mémoire en salle.
-->

### 3.3 L'article 323-3-1 et le « motif légitime »

L'article 323-3-1 vise la **détention ou la diffusion d'outils** d'attaque. Lu seul, il semblerait interdire ce que nous allons faire — écrire un scanner, un sniffer, un cheval de Troie. Mais la loi réserve le cas du **motif légitime** : la recherche, l'enseignement, la sécurité informatique.

Nos scripts relèvent exactement de ce motif : ils sont écrits pour un cours, exécutés dans un laboratoire fermé, et ne visent jamais une cible réelle. **C'est le contexte qui les rend légaux.** Sortir ce code du laboratoire pour s'en servir ailleurs, c'est sortir du motif légitime — et le même fichier change alors de nature aux yeux de la loi.

### 3.4 Les données personnelles et le RGPD

Dès qu'une attaque touche des **données personnelles** (identifiants, adresses, e-mails, photos), le **RGPD** s'ajoute au Code pénal, avec ses propres obligations et sanctions. Dans le laboratoire, toutes les données sont **fictives** : comptes jouets, e-mails inventés, contenus bidons. On ne s'exerce jamais sur les données réelles d'un camarade, d'un enseignant ou d'un tiers.

---

## 4. La méthode : la kill chain

### 4.1 Les sept étapes d'une intrusion

Une attaque sérieuse n'est pas un coup de chance ; elle suit des étapes. Le modèle le plus répandu pour les décrire est la *cyber kill chain*, formalisée par Lockheed Martin :

1. **Reconnaissance** — repérer la cible, ses machines, ses services.
2. **Armement** — préparer l'outil ou la charge adaptés à ce qu'on a trouvé.
3. **Livraison** — amener cet outil jusqu'à la cible.
4. **Exploitation** — déclencher la faille pour exécuter du code.
5. **Installation** — s'implanter durablement sur la machine.
6. **Commande & contrôle** — piloter la machine compromise à distance.
7. **Actions** — atteindre le but : voler des données, détruire, rebondir.

Ces étapes sont la **colonne vertébrale du module** : nos parties les suivent dans l'ordre. La reconnaissance occupe une partie entière ; la livraison et l'installation forment la post-exploitation ; la commande & contrôle, c'est le cheval de Troie piloté qu'on construira.

### 4.2 L'asymétrie qui favorise le défenseur

Chaque maillon de la chaîne est une occasion de **détecter et d'arrêter** l'attaque. D'où une asymétrie fondamentale :

> L'attaquant doit réussir **toutes** les étapes. Le défenseur n'a besoin d'en casser **qu'une seule**.

C'est précisément pour cela qu'on apprend l'attaque maillon par maillon : pour savoir où, et comment, poser la défense. La dernière partie du module reviendra sur chaque maillon vu en chemin.

### 4.3 Au-delà de la kill chain

La kill chain est une bonne carte mentale de départ, mais elle est ancienne et un peu grossière. Le référentiel de référence aujourd'hui est **MITRE ATT&CK**, qui catalogue finement les techniques réellement observées. On pourra l'approfondir par la suite ; pour ce module, les sept étapes suffisent.

---

## 5. Le laboratoire

### 5.1 Un réseau à part

Tout le module se déroule sur un **réseau dédié au BTS, isolé** : rien n'en sort, ni vers Internet, ni vers le réseau de l'établissement. C'est cet isolement qui autorise tout le reste — y compris les manipulations destructrices. On travaille sur des **instantanés** (*snapshots*) des machines : après une attaque qui casse une cible, on la remet à neuf en un clic.

> **La règle d'or.** Un outil ne vise **jamais** une adresse située hors du laboratoire. Jamais de « vite fait sur un vrai site ».

<!--
TODO (enseignant) : décrire la topologie réelle de la salle — type de réseau
du virtualiseur (hôte seul / réseau interne), nom exact du réseau isolé, et
vérifier qu'aucune carte NAT n'est active pendant les TP. Adapter au
virtualiseur installé (VirtualBox / VMware / Proxmox).
-->

### 5.2 Les machines

Le laboratoire réunit quatre rôles :

- **L'attaquant** — une machine virtuelle **Ubuntu**. On ne prend pas Kali (la distribution des livres, où tout est préinstallé) : on installera chaque outil nous-mêmes, pour comprendre ce qu'on lance. Conséquence pratique : on apprendra les commandes réseau modernes `ip` et `ss` plutôt que les anciennes `ifconfig` et `netstat`, et on isolera nos bibliothèques Python dans un environnement virtuel dès le départ.
- **La cible Linux** — une machine volontairement vulnérable, conçue pour l'apprentissage.
- **La cible web** — une application web vulnérable, lancée en conteneur.
- **La cible Windows** — une machine jetable, pour la partie post-exploitation (chevaux de Troie, élévation de privilèges), propre à Windows.

On s'imaginera que ces cibles forment le système d'information d'un **studio de VFX fictif**, qui servira de fil rouge à tout le module.

<!--
TODO (enseignant) : figer les images/versions retenues en salle avant la
rentrée (cible Linux type Metasploitable 2 ; cible web type OWASP Juice Shop
ou DVWA en Docker ; version de la VM Windows jetable). Prévoir aussi le point
d'accès Wi-Fi dédié pour le TP sans fil de la partie Reconnaissance.
-->

### 5.3 Les règles du laboratoire

Quatre règles tiennent lieu de **règles d'engagement** — la version pédagogique du document qu'un testeur d'intrusion signe avant une mission réelle :

1. Tout reste **hors ligne**, sur le réseau dédié.
2. **Instantané avant** chaque TP destructeur, restauration après.
3. Aucune **donnée réelle** : comptes et contenus fictifs seulement.
4. Les outils produits et les comptes rendus restent **dans le périmètre** du cours.

### 5.4 La charte

Avant le premier outil, chacun **signe une charte** reprenant le périmètre autorisé et ces règles, et s'engageant à ne rien entreprendre hors du laboratoire. Ce n'est pas une formalité administrative : savoir **cadrer une mission par écrit** est une compétence attendue d'un professionnel de la sécurité, au même titre que savoir manier un outil.

<!--
TODO (enseignant) : rédiger la charte à faire signer (document séparé, sur le
modèle des fiches du cours 02) et la fiche d'installation pas à pas de la VM
Ubuntu (ISO, rattachement au réseau isolé, premier instantané « machine neuve »).
-->

---

## À vous

> **À vous 1.** Pour chacune des situations suivantes, dites s'il s'agit d'un chapeau blanc, gris ou noir, et pourquoi : (a) un employé teste la solidité du mot de passe de son collègue « pour rire » ; (b) une entreprise mandate un cabinet pour simuler une attaque sur son site ; (c) un étudiant découvre une faille sur le site de son lycée et la publie sur un forum sans prévenir personne.

> **À vous 2.** Un ami vous dit : « ce n'est pas grave, je suis juste entré sur le serveur, je n'ai rien modifié. » Que répondez-vous, en vous appuyant sur les articles 323-1 et 323-7 ?

> **À vous 3.** Reliez chaque partie du module (§ 1.2) à une ou plusieurs étapes de la kill chain (§ 4.1).

> **À vous 4 — pratique.** Montez votre machine virtuelle Ubuntu, rattachez-la au réseau isolé du laboratoire, et prenez un premier instantané nommé « machine neuve ». Vérifiez qu'elle n'a **pas** accès à Internet.
