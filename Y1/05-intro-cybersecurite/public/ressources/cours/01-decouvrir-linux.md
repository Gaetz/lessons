# Partie 1 — Découvrir Linux

> **Module :** Introduction à la cybersécurité — Linux et Python
> **Source :** *Linux Basics for Hackers* (OccupyTheWeb, 2025), chapitres 1, 2, 4, 6, 7, 8, 11, 12 et 16
> **Objectif :** faire du système Linux un terrain familier — s'y déplacer, y lire et filtrer du texte, y installer ses outils, y maîtriser les processus et les services, et écrire ses premiers scripts, jusqu'à un scanner de ports.

Cette partie se déroule en **cinq séances**, toutes dans la VM Ubuntu du laboratoire. On part de zéro : à la fin, on sait vivre dans un terminal, lire les journaux d'un système, monter sa panoplie d'outils et automatiser une tâche. Chaque séance se clôt par des exercices « À vous ».

---

## Séance 1 — Le shell : naviguer et chercher

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- expliquer ce qu'est un shell et lire une invite de commande ;
- vous repérer dans l'arborescence Linux et utiliser chemins absolus et relatifs ;
- lister, créer, copier, déplacer et supprimer fichiers et dossiers ;
- retrouver un fichier ou une commande avec `find`, `locate`, `which` ;
- trouver l'aide d'une commande avec `man` et `--help`.

> ⚠️ Tout se fait dans la VM Ubuntu du laboratoire, sur un instantané « machine neuve ». Aucune de ces commandes n'est dangereuse pour une autre machine, mais `rm` peut détruire vos propres fichiers : lisez le § 4 avant de l'employer.

---

### 1. Le shell, le terminal, l'invite

Le **terminal** est la fenêtre ; le **shell** est le programme qui tourne dedans et interprète ce que vous tapez. Sous Ubuntu, le shell par défaut est **Bash**. Quand vous ouvrez un terminal, Bash affiche une **invite** (*prompt*) et attend :

```
etudiant@ubuntu-labo:~$
```

On y lit, dans l'ordre : l'utilisateur (`etudiant`), la machine (`ubuntu-labo`), le dossier courant (`~`, c'est-à-dire votre dossier personnel), puis `$` qui signale un utilisateur normal (le super-utilisateur `root` aurait `#`).

**Pourquoi un attaquant vit dans le shell ?** Parce qu'il est partout (tout serveur Linux en a un), parce qu'il s'automatise (un script rejoue cent fois la même chose), et parce qu'une intrusion réelle n'offre souvent qu'un shell — pas de souris, pas de fenêtres.

---

### 2. L'arborescence et les chemins

Linux range tout dans **un seul arbre** qui part de la racine `/`. Quelques branches utiles :

| Dossier | Contenu |
|---|---|
| `/` | la racine, le sommet de l'arbre |
| `/home` | les dossiers personnels des utilisateurs |
| `/etc` | les fichiers de configuration du système |
| `/bin`, `/usr/bin` | les programmes (commandes) |
| `/var/log` | les journaux du système |
| `/tmp` | les fichiers temporaires |

On se situe toujours **quelque part** : le dossier courant. Pour l'afficher :

```bash
pwd          # print working directory
```

Un **chemin absolu** part de la racine (`/var/log/auth.log`). Un **chemin relatif** part du dossier courant (`log/auth.log` si on est déjà dans `/var`). Trois raccourcis :

- `~` votre dossier personnel (`/home/etudiant`)
- `.` le dossier courant
- `..` le dossier parent

---

### 3. Se déplacer et regarder

```bash
cd /var/log      # aller dans un dossier (change directory)
cd ..            # remonter d'un cran
cd ~             # revenir chez soi (ou juste : cd)
ls               # lister le dossier courant
ls -l            # format long : droits, taille, date
ls -a            # montrer aussi les fichiers cachés (commençant par .)
ls -la /etc      # on combine, et on vise un dossier précis
```

Un fichier dont le nom commence par un point est **caché** : c'est une convention, pas une protection. Beaucoup de fichiers de configuration (`.bashrc`) sont ainsi. Pour lire un fichier texte court :

```bash
cat /etc/hostname      # affiche tout d'un coup
less /etc/passwd       # feuillette (q pour quitter, / pour chercher)
```

---

### 4. Créer, copier, déplacer, supprimer

```bash
mkdir butin              # créer un dossier
touch notes.txt          # créer un fichier vide (ou mettre sa date à jour)
cp notes.txt copie.txt   # copier
mv copie.txt butin/      # déplacer (ou renommer)
rm notes.txt             # supprimer un fichier
rm -r butin              # supprimer un dossier et son contenu
```

> ⚠️ **`rm` ne met pas à la corbeille : il efface.** Il n'y a pas d'annulation. Méfiez-vous surtout de `rm -r` et ne lancez jamais `rm -rf /` ni rien d'approchant. Dans le doute, listez d'abord avec `ls` ce que vous vous apprêtez à supprimer.

---

### 5. Retrouver n'importe quoi

```bash
which nmap               # où est le programme « nmap » ? (s'il est installé)
find /etc -name "*.conf" # chercher par nom, récursivement, à partir de /etc
find / -perm -4000 2>/dev/null   # (on y reviendra) les binaires spéciaux
locate auth.log          # recherche instantanée dans un index
```

Sous Ubuntu, `locate` n'est pas installé d'origine et son index doit exister :

```bash
sudo apt install plocate     # installe la commande
sudo updatedb                # (re)construit l'index
```

`find` est plus lent mais toujours exact et présent partout — c'est l'outil du hacker sur une machine qu'il découvre. Le `2>/dev/null` à la fin masque les erreurs « permission refusée » : on verra les redirections à la séance suivante.

---

### 6. Demander de l'aide

Deux réflexes, toujours disponibles hors ligne :

```bash
man ls          # le manuel complet d'une commande (q pour quitter)
ls --help       # l'aide courte, souvent suffisante
```

**Idée clé :** on ne retient pas les options par cœur. On retient le nom de la commande et le réflexe `man`.

---

### Exercices

> **À vous 1.** Sans quitter le terminal, répondez : dans quel dossier êtes-vous ? Combien de fichiers (cachés compris) contient votre dossier personnel ? Quel shell tourne (indice : `echo $0`) ?

> **À vous 2.** Créez l'arborescence `labo/cibles` et `labo/outils`, placez-y un fichier `notes.txt`, puis renommez `labo` en `operation`. Vérifiez à chaque étape avec `ls -R`.

> **À vous 3 — chasse au trésor.** Un fichier nommé `drapeau.txt` est caché quelque part sous `/etc` (votre enseignant l'y aura déposé). Retrouvez-le avec `find`, puis affichez son contenu. Indiquez son chemin absolu.

> **À vous 4.** Trouvez où se cache le programme `python3`, puis ouvrez la première page de son manuel et notez à quoi sert l'option `-m`.

---

## Séance 2 — Texte, filtres et journaux

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- rediriger la sortie d'une commande vers un fichier et enchaîner des commandes avec un tube ;
- filtrer du texte avec `grep`, `cut`, `sort`, `uniq`, `wc` ;
- extraire et filtrer des colonnes avec `awk` ;
- remplacer du texte avec `sed` ;
- interroger les journaux du système avec `journalctl` ;
- repérer une tentative d'intrusion par force brute dans les journaux.

---

### 1. Entrées, sorties, redirections

Une commande lit une **entrée** et produit deux sorties : la sortie **standard** (le résultat) et la sortie **d'erreur** (les messages d'erreur). On les détourne :

```bash
ls -l > liste.txt        # écrit le résultat dans un fichier (écrase)
ls -l >> liste.txt       # ajoute à la fin du fichier
commande 2> erreurs.txt  # détourne les erreurs
commande 2>/dev/null     # jette les erreurs (le « trou noir » du système)
```

`/dev/null` est un fichier spécial qui avale tout ce qu'on y écrit : pratique pour taire les erreurs sans polluer l'écran.

---

### 2. Le tube : enchaîner les commandes

Le **tube** (*pipe*, `|`) envoie la sortie d'une commande dans l'entrée de la suivante. C'est l'idée centrale de la ligne de commande Unix : de petits outils simples, combinés.

```bash
cat /etc/passwd | less             # feuilleter un résultat
ls /usr/bin | wc -l                # compter les programmes installés
```

`wc -l` compte les lignes. On va maintenant intercaler des filtres entre les tubes.

---

### 3. Filtrer : grep

`grep` ne garde que les lignes qui contiennent un motif. C'est l'outil le plus utilisé du module :

```bash
grep root /etc/passwd          # les lignes contenant « root »
grep -i Error journal.txt      # -i : ignorer la casse (Error, error, ERROR)
grep -n sshd journal.txt       # -n : afficher le numéro de ligne
grep -r "mot de passe" .       # -r : chercher récursivement dans un dossier
grep -v "^#" fichier.conf      # -v : INVERSER — les lignes SANS le motif
```

Le motif peut être une **expression régulière** : `^#` signifie « commence par `#` ». La dernière commande affiche donc une configuration débarrassée de ses commentaires.

---

### 4. Découper, extraire, trier

```bash
cut -d: -f1 /etc/passwd        # champ 1, séparateur « : » → les noms d'utilisateurs
sort noms.txt                  # trier
sort noms.txt | uniq           # trier puis supprimer les doublons adjacents
sort ips.txt | uniq -c | sort -rn   # compter les occurrences, du plus fréquent au moins
```

Cette dernière chaîne est un classique de l'analyse de journaux : elle répond à « quelle adresse revient le plus souvent ? ».

**`awk`, le couteau suisse des colonnes.** Là où `cut` ne sait que découper sur un séparateur simple, `awk` traite chaque ligne comme une suite de champs (`$1`, `$2`, …) et peut **poser des conditions** :

```bash
awk '{print $1}' acces.log                 # le 1er champ de chaque ligne
awk -F: '{print $1, $3}' /etc/passwd       # -F: → séparateur « : » ; nom et UID
awk '$9 == 404 {print $7}' acces.log       # les URL (champ 7) dont le code HTTP (champ 9) est 404
awk '{print $1}' acces.log | sort | uniq -c | sort -rn   # top des adresses
```

`$9 == 404` est une **condition** : `awk` n'agit que sur les lignes qui la vérifient. C'est ce qui le rend précieux pour fouiller un journal — isoler les erreurs, une adresse, une tranche horaire — sans écrire une ligne de Python. On s'en resservira en partie Défense.

---

### 5. Remplacer : sed

`sed` applique une transformation à un flux de texte. Le plus courant est le remplacer :

```bash
sed 's/ancien/nouveau/' fichier.txt    # remplace la 1re occurrence par ligne
sed 's/ancien/nouveau/g' fichier.txt   # g : toutes les occurrences
```

Par défaut `sed` affiche le résultat sans toucher au fichier. Utile pour nettoyer une sortie avant de la relire.

---

### 6. Les journaux du système : journalctl

Ubuntu, comme Kali, utilise **systemd** : les journaux sont centralisés et se lisent avec `journalctl` (et non en ouvrant des fichiers un par un).

```bash
journalctl                      # tout le journal (q pour quitter)
journalctl -e                   # sauter à la fin (les événements récents)
journalctl -u ssh               # seulement le service SSH
journalctl --since "today"      # depuis ce matin
journalctl -p err               # seulement les erreurs et au-dessus
```

Les messages ont une **priorité** (de `debug`, le plus bavard, à `emerg`, le plus grave) et une **origine** (le service concerné). On filtre sur l'une et l'autre pour ne pas se noyer.

---

### 7. Lire une attaque dans les journaux

Quand quelqu'un essaie de deviner un mot de passe SSH en boucle (**force brute**), chaque échec laisse une trace. On la retrouve :

```bash
journalctl -u ssh | grep "Failed password"
```

Puis on cherche **d'où** viennent ces tentatives, et laquelle revient le plus :

```bash
journalctl -u ssh | grep "Failed password" \
  | grep -oE "from [0-9.]+" | sort | uniq -c | sort -rn
```

On lit de gauche à droite : on garde les échecs, on extrait « from <adresse> », on compte, on classe. Une adresse avec des centaines d'échecs en quelques minutes **est** l'attaque. On vient, sans aucun outil spécialisé, de faire de la détection — exactement ce qu'on automatisera en Python dans la partie Défense.

> ⚠️ Le chapitre 11 de *Linux Basics for Hackers* montre aussi comment **effacer** ces traces. On ne l'étudie que pour comprendre l'inverse : savoir que des traces ont été effacées est, pour un défenseur, un signal d'alerte.

---

### Exercices

> **À vous 1.** Affichez la liste des utilisateurs du système (champ 1 de `/etc/passwd`), triée par ordre alphabétique, sans doublon. Combien y en a-t-il ?

> **À vous 2.** À partir d'un fichier de configuration de votre choix dans `/etc`, affichez-le sans ses lignes de commentaire ni ses lignes vides (indice : deux `grep -v` enchaînés).

> **À vous 3 — détection.** Votre enseignant a généré des tentatives SSH dans le journal. Donnez l'adresse qui a le plus échoué et le nombre d'échecs, avec la chaîne de commandes du § 7. Expliquez chaque maillon.

> **À vous 4.** Comptez combien de fois le mot `error` (quelle que soit la casse) apparaît dans les événements du jour (`journalctl --since today`).

> **À vous 5 — avec `awk`.** À partir d'un journal d'accès web fourni par votre enseignant, affichez uniquement les adresses ayant provoqué une erreur `404`, puis classez-les de la plus fréquente à la moins fréquente. Expliquez le rôle de la condition dans votre commande `awk`.

---

## Séance 3 — Installer des logiciels, monter la panoplie

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- mettre à jour l'index des paquets et installer un logiciel avec `apt` ;
- rechercher, retirer et interroger un paquet ;
- expliquer ce qu'est un dépôt et pourquoi on ne télécharge pas n'importe où ;
- cloner et installer un outil distribué sur `git` ;
- installer la panoplie du module et vérifier qu'elle fonctionne.

> ⚠️ **Ubuntu, pas Kali.** Les livres supposent Kali, où les outils d'attaque sont préinstallés. Sur Ubuntu, on les installe soi-même — c'est volontaire : on comprend mieux un outil qu'on a dû chercher et installer.

---

### 1. apt : installer et mettre à jour

`apt` est le gestionnaire de paquets d'Ubuntu. Un **paquet** est un logiciel prêt à installer, avec ses dépendances, vérifié par la distribution.

```bash
sudo apt update              # rafraîchir la LISTE des paquets disponibles
sudo apt upgrade             # mettre à jour les paquets installés
sudo apt install nmap        # installer un paquet
sudo apt remove nmap         # le retirer
sudo apt search sniffer      # chercher un paquet par mot-clé
apt show nmap                # voir la description, la version, les dépendances
```

Deux temps à ne pas confondre : `update` met à jour **la liste** (ce qui existe), `upgrade` met à jour **les logiciels** eux-mêmes. On fait toujours `update` avant d'installer.

Le `sudo` exécute la commande en **administrateur** : installer un logiciel modifie le système, ce qu'un utilisateur normal n'a pas le droit de faire. On reverra `sudo` et les droits dans la partie Post-exploitation.

---

### 2. Les dépôts : d'où viennent les paquets

`apt` ne télécharge pas au hasard : il interroge une liste de **dépôts** (*repositories*) de confiance, déclarés dans `/etc/apt/sources.list` et le dossier `/etc/apt/sources.list.d/`. Chaque paquet est signé ; `apt` refuse une signature invalide.

**Idée clé pour la sécurité :** ajouter un dépôt, c'est accorder une confiance totale à celui qui le tient — il pourra installer ce qu'il veut sur votre machine. On n'ajoute un dépôt que si on sait à qui il est.

---

### 3. git : installer un outil qui n'est pas en paquet

Beaucoup d'outils de sécurité sont distribués sur des forges comme GitHub, pas en paquet `apt`. On les récupère avec `git` :

```bash
sudo apt install git                          # une fois pour toutes
git clone https://github.com/exemple/outil.git
cd outil
less README.md                                # TOUJOURS lire avant de lancer
```

> ⚠️ Un dépôt `git` est du code écrit par un inconnu. Avant de l'exécuter, on lit le `README` et, idéalement, le code. Dans le laboratoire isolé, le risque est contenu ; c'est justement l'endroit pour prendre ce réflexe.

---

### 4. La panoplie du module

On installe maintenant les outils qui reviendront dans les parties suivantes. Un seul `apt install` suffit :

```bash
sudo apt update
sudo apt install nmap netcat-openbsd tcpdump wireshark \
  john hydra aircrack-ng git curl
```

| Outil | À quoi il sert | Partie |
|---|---|---|
| `nmap` | cartographier un réseau, trouver les services | Reconnaissance |
| `netcat` | ouvrir une connexion brute, tester un port | Reconnaissance |
| `tcpdump`, `wireshark` | capturer et lire le trafic réseau | Reconnaissance |
| `john` | casser des mots de passe hors ligne | Python |
| `hydra` | tester des mots de passe en ligne | Attaque applicative |
| `aircrack-ng` | auditer un réseau Wi-Fi | Reconnaissance |

Pour vérifier qu'un outil est bien là, on demande sa version :

```bash
nmap --version
```

<!--
TODO (enseignant) : l'installation de wireshark pose une question « les non-root
peuvent-ils capturer ? » — valider le choix en salle. hydra et aircrack-ng
peuvent être réservés aux séances concernées si on veut alléger l'install
initiale. Vérifier les noms de paquets exacts sur la version d'Ubuntu de la salle.
-->

---

### 5. Un mot sur Python (préparation)

Les bibliothèques Python du module (scapy, requests…) ne s'installent **pas** avec `apt`, mais avec `pip`, dans un **environnement virtuel**. Ubuntu refuse d'ailleurs `pip` en dehors d'un tel environnement. On verra tout cela à la première séance de Python ; retenez seulement que les outils système passent par `apt`, les bibliothèques Python par `pip`.

---

### Exercices

> **À vous 1.** Mettez à jour la liste des paquets, puis installez `tree`. Utilisez-le pour afficher l'arborescence de votre dossier personnel. Retirez-le ensuite.

> **À vous 2.** Cherchez un paquet dont la description contient le mot « password ». Affichez la description détaillée de l'un d'eux sans l'installer.

> **À vous 3.** Installez la panoplie du § 4, puis écrivez une seule ligne de commande qui affiche la version de `nmap`, `hydra` et `aircrack-ng` à la suite (indice : `;` sépare deux commandes).

> **À vous 4.** Ouvrez `/etc/apt/sources.list` (ou un fichier de `sources.list.d/`) et repérez l'adresse d'un dépôt. En une phrase, expliquez pourquoi il serait imprudent d'y ajouter un dépôt trouvé sur un forum.

---

## Séance 4 — Processus, services et environnement

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- lister et interpréter les processus en cours ;
- mettre en arrière-plan, relancer et arrêter un processus ;
- démarrer, arrêter et interroger un service avec `systemctl` ;
- lister les services actifs et repérer ceux qui exposent le réseau ;
- lire et modifier des variables d'environnement, dont le `PATH` ;
- expliquer comment un `PATH` mal réglé devient une faille.

---

### 1. Les processus

Un **processus** est un programme en train de s'exécuter. Chacun a un numéro, le **PID**. Pour les voir :

```bash
ps aux                   # tous les processus, avec utilisateur et consommation
ps aux | grep ssh        # ne garder que ceux liés à ssh
top                      # vue vivante, triée par charge (q pour quitter)
```

`ps aux` est un réflexe du hacker sur une machine qu'il découvre : quels services tournent, sous quel utilisateur, avec quels arguments (un mot de passe passé en argument y serait visible de tous).

---

### 2. Maîtriser un processus

```bash
./scan.sh &              # lancer en arrière-plan (& rend la main tout de suite)
jobs                     # lister les tâches de ce terminal
fg                       # ramener la dernière au premier plan
kill 1337                # demander au processus 1337 de s'arrêter
kill -9 1337             # le forcer (dernier recours)
```

`Ctrl+C` interrompt le processus au premier plan ; `Ctrl+Z` le suspend (on le reprend avec `fg` ou `bg`). On mettra un scan long en arrière-plan pour continuer à travailler.

---

### 3. Les services

Un **service** (ou *daemon*) est un programme qui tourne en permanence en arrière-plan : serveur SSH, serveur web, base de données… Sous Ubuntu, on les pilote avec `systemctl` :

```bash
systemctl status ssh         # état : actif ? depuis quand ? dernières lignes de journal
sudo systemctl start ssh     # démarrer
sudo systemctl stop ssh      # arrêter
sudo systemctl restart ssh   # redémarrer
sudo systemctl enable ssh    # démarrer automatiquement au prochain boot
sudo systemctl disable ssh   # ne plus démarrer au boot
```

Pour voir l'ensemble des services et lesquels tournent vraiment :

```bash
systemctl list-units --type=service                    # tous les services chargés
systemctl list-units --type=service --state=running    # seulement ceux qui tournent
```

Tous ne se valent pas : ceux qui **écoutent le réseau** (serveur SSH, web, base de données) sont les plus exposés. On croisera cette liste avec `ss -tlnp` (partie 3), qui montre les ports ouverts et le processus derrière chacun.

**Lien avec la sécurité :** chaque service qui écoute est une **porte**. La première question d'un défenseur est « ai-je besoin de ce service ? » ; celle d'un attaquant, « quels services sont ouverts ? ». On croisera `systemctl status` et le scan de ports de la séance suivante : ils décrivent la même réalité, vue de l'intérieur et de l'extérieur. Un service inutile qu'on oublie d'arrêter — laissé avec sa configuration par défaut ou un mot de passe d'usine — est l'une des portes d'entrée les plus courantes. Réduire la surface d'attaque, c'est d'abord **désactiver ce qui ne sert pas** (`systemctl disable`).

---

### 4. Les variables d'environnement

Le shell garde des **variables** qui décrivent votre session. Pour les voir et les lire :

```bash
env                      # toutes les variables d'environnement
echo $HOME               # la valeur d'une variable
echo $PATH               # la liste des dossiers où le shell cherche les programmes
```

On en définit une pour la session courante, ou on l'**exporte** pour qu'elle passe aux programmes lancés ensuite :

```bash
cible=192.168.56.10          # variable locale au shell
export CIBLE=192.168.56.10   # variable d'environnement (héritée par les programmes)
```

Pour qu'une variable persiste d'une session à l'autre, on l'ajoute à `~/.bashrc`, le fichier lu à chaque ouverture de terminal.

---

### 5. Le PATH, et pourquoi c'est une cible

Quand vous tapez `nmap`, le shell ne fouille pas tout le disque : il parcourt, **dans l'ordre**, les dossiers listés dans `$PATH`, et exécute le premier `nmap` qu'il trouve.

```bash
echo $PATH
# /usr/local/bin:/usr/bin:/bin:/usr/local/sbin:/usr/sbin
```

Imaginez qu'un attaquant ait placé un faux programme nommé `ls` dans un dossier qui apparaît **avant** `/bin` dans votre `PATH`. En tapant `ls`, vous exécuteriez le sien — avec vos droits.

```bash
# DÉMONSTRATION EN LABO SEULEMENT
mkdir ~/piege
echo -e '#!/bin/bash\necho "piégé !"; /bin/ls "$@"' > ~/piege/ls
chmod +x ~/piege/ls
export PATH=~/piege:$PATH      # on place le piège EN TÊTE
ls                             # exécute le faux ls, qui appelle ensuite le vrai
```

> ⚠️ Démonstration à faire **uniquement** dans la VM, puis à annuler en fermant le terminal (le `PATH` modifié n'était que pour la session). Elle illustre une vraie technique d'élévation de privilèges : un `PATH` qui contient un dossier modifiable par n'importe qui est une faille. Côté défense, on s'assure que le `PATH`, surtout celui de `root`, ne contient que des dossiers protégés.

---

### Exercices

> **À vous 1.** Lancez une commande longue (par exemple `sleep 120`), suspendez-la avec `Ctrl+Z`, renvoyez-la en arrière-plan avec `bg`, retrouvez-la dans `jobs`, puis arrêtez-la avec `kill`.

> **À vous 2.** Le service SSH tourne-t-il sur votre VM ? Donnez la commande qui répond, et la ligne de sa sortie qui l'indique. Arrêtez-le, vérifiez, puis redémarrez-le.

> **À vous 3.** Affichez votre `PATH`. Combien de dossiers contient-il ? L'un d'eux est-il modifiable par un utilisateur normal ? (indice : `ls -ld` sur chaque dossier.)

> **À vous 4 — démonstration.** Reproduisez le piège du § 5 dans votre VM. Expliquez en deux phrases pourquoi l'ordre des dossiers dans le `PATH` est ce qui rend l'attaque possible, et comment on s'en protège.

> **À vous 5 — surface d'attaque.** Listez les services en cours d'exécution sur votre VM. Pour trois d'entre eux, dites s'ils écoutent le réseau et, si oui, lesquels vous désactiveriez sur une machine qui n'en a pas besoin. Justifiez.

---

## Séance 5 — Bash : premier scanner de ports

### Objectifs pédagogiques

À l'issue de cette séance, vous serez capable de :

- écrire, rendre exécutable et lancer un script Bash ;
- utiliser variables, arguments, conditions et boucles ;
- écrire un scanner de ports élémentaire ;
- planifier l'exécution automatique d'un script avec `cron`.

> ⚠️ Le scanner ne vise **que** les cibles du laboratoire. Scanner une machine qu'on n'a pas le droit de toucher est une tentative d'intrusion (Code pénal art. 323-1, 323-7) — revoir le cours sur le cadre.

---

### 1. Un script, c'est une suite de commandes

Un script Bash est un fichier texte qui contient les commandes qu'on taperait à la main. Première ligne obligatoire, le **shebang**, qui dit quel interpréteur l'exécute :

```bash
#!/bin/bash
echo "Bonjour, hackers !"
```

On l'enregistre dans `bonjour.sh`, on le rend **exécutable**, puis on le lance :

```bash
chmod +x bonjour.sh
./bonjour.sh
```

Le `./` est nécessaire : sans lui, le shell chercherait `bonjour.sh` dans le `PATH` (revoir la séance précédente) et ne le trouverait pas.

---

### 2. Variables, arguments, saisie

```bash
#!/bin/bash
cible="192.168.56.10"          # une variable (pas d'espace autour du =)
echo "On vise $cible"

echo "Premier argument : $1"   # $1, $2… : les arguments passés au script
echo "Nombre d'arguments : $#"

read -p "Quelle cible ? " rep  # demander à l'utilisateur
echo "Tu as choisi $rep"
```

Lancé par `./script.sh 80 443`, `$1` vaut `80` et `$2` vaut `443`. Les arguments rendent un script réutilisable.

---

### 3. Conditions et boucles

```bash
#!/bin/bash
if [ "$1" = "" ]; then
  echo "Usage : $0 <cible>"    # $0 est le nom du script
  exit 1
fi

for port in 22 80 443; do
  echo "On regarde le port $port"
done
```

Le test `[ ... ]` évalue une condition ; `exit 1` arrête le script avec un code d'erreur. La boucle `for` répète un bloc pour chaque valeur d'une liste — c'est elle qui va balayer les ports.

---

### 4. Notre premier scanner de ports

Bash sait ouvrir une connexion réseau via le pseudo-fichier `/dev/tcp/<hôte>/<port>`. Si la connexion réussit, le port est **ouvert** :

```bash
#!/bin/bash
# scan.sh — scanner de ports minimal. LABO UNIQUEMENT.
if [ "$1" = "" ]; then
  echo "Usage : $0 <cible>"
  exit 1
fi
cible="$1"

echo "Scan de $cible..."
for port in 22 80 443 3306 8080; do
  # on tente d'ouvrir la connexion ; 2>/dev/null tait les échecs
  if timeout 1 bash -c "echo > /dev/tcp/$cible/$port" 2>/dev/null; then
    echo "port $port : OUVERT"
  fi
done
echo "Terminé."
```

```bash
chmod +x scan.sh
./scan.sh 192.168.56.10
```

On a reconstruit, en dix lignes, le principe de `nmap` : tenter une connexion sur une liste de ports et signaler ceux qui répondent. `nmap` fait cela en mieux (plus vite, plus discrètement, en identifiant le service) — mais on sait maintenant ce qu'il fait **sous le capot**. On refera ce scanner en Python, en plus solide.

**Idée clé :** un port ouvert est un service qui écoute (revoir `systemctl status`). Le scan, c'est la première étape de la kill chain — la reconnaissance.

---

### 5. Planifier avec cron

`cron` exécute des commandes à intervalle régulier. On édite sa table de tâches :

```bash
crontab -e        # ouvrir sa table (choisir nano si on demande l'éditeur)
```

Chaque ligne a cinq champs de temps (minute, heure, jour du mois, mois, jour de la semaine) puis la commande :

```
# min heure jour mois jsem   commande
  0   3    *    *    *       /home/etudiant/scan.sh 192.168.56.10 >> /home/etudiant/scan.log
```

Cet exemple lance le scan chaque nuit à 3 h et ajoute le résultat à un journal. Côté sécurité, `cron` est à double tranchant : c'est l'outil du défenseur pour des vérifications régulières… et une cachette classique de l'attaquant, qui y planque une tâche qui le reconnecte. Inspecter les tâches planifiées fait partie de l'analyse d'une machine compromise.

---

### Exercices

> **À vous 1.** Écrivez un script `salut.sh` qui prend un prénom en argument et affiche « Bonjour <prénom> ». S'il n'y a pas d'argument, il affiche son mode d'emploi et s'arrête avec `exit 1`.

> **À vous 2.** Modifiez le scanner pour que la **liste des ports** soit passée en arguments (`./scan.sh 192.168.56.10 22 80 443`) au lieu d'être écrite en dur (indice : boucler sur `"$@"` en sautant le premier argument).

> **À vous 3.** Lancez le scanner contre une cible du laboratoire. Quels ports sont ouverts ? Pour chacun, dites quel service vous imaginez derrière.

> **À vous 4.** Écrivez une ligne `cron` qui exécute votre scanner toutes les 15 minutes et ajoute l'heure puis le résultat dans un fichier journal. Expliquez les cinq champs de temps.
