---
layout: section
breadcrumb: Linux
---

# Partie 1 — Découvrir Linux

<!--
Cinq séances, toutes dans la VM Ubuntu du laboratoire. On part de zéro : à la
fin, on sait vivre dans un terminal, lire les journaux d'un système, monter sa
panoplie d'outils et automatiser une tâche, jusqu'à un scanner de ports. Chaque
séance se clôt par des « À vous ».
-->

---
layout: section
breadcrumb: Linux
---

# Séance 1 — Le shell : naviguer et chercher

<!--
Objectifs : lire une invite, se repérer dans l'arborescence, manipuler fichiers
et dossiers, retrouver un fichier ou une commande, trouver l'aide. Tout se passe
dans la VM, sur un instantané « machine neuve ».
-->

---
layout: default
breadcrumb: Linux
---

# Le terminal, le shell, l'invite

Le **terminal** est la fenêtre ; le **shell** (Bash sous Ubuntu) interprète ce qu'on tape.

```
etudiant@ubuntu-labo:~$
```

Utilisateur · machine · dossier courant (`~`) · `$` (utilisateur normal ; `#` = root).

**⚠️ Tout se fait dans la VM, sur un instantané « machine neuve » ; `rm` peut détruire vos propres fichiers (voir plus loin).**

<!--
Le shell est le terrain de l'attaquant : il est partout (tout serveur Linux en a
un), il s'automatise (un script rejoue cent fois la même chose), et une intrusion
réelle n'offre souvent qu'un shell — pas de souris, pas de fenêtres. L'invite se
lit de gauche à droite ; on la montre en direct dans la VM.
-->

---
layout: default
breadcrumb: Linux
---

# Un seul arbre, une racine `/`

| Dossier | Contenu |
|---|---|
| `/` | la racine, le sommet de l'arbre |
| `/home` | les dossiers personnels |
| `/etc` | les fichiers de configuration |
| `/bin`, `/usr/bin` | les programmes (commandes) |
| `/var/log` | les journaux du système |

<!--
Linux range tout dans un seul arbre qui part de la racine. On ne détaille pas
chaque branche : on retient que la config vit dans /etc et les journaux dans
/var/log, deux dossiers qu'on rouvrira sans cesse dans le module.
-->

---
layout: default
breadcrumb: Linux
---

# Chemins absolus, chemins relatifs

```bash
pwd          # print working directory : où suis-je ?
```

- Absolu : part de la racine (`/var/log/auth.log`)
- Relatif : part du dossier courant (`log/auth.log` depuis `/var`)
- `~` dossier personnel · `.` dossier courant · `..` dossier parent

<!--
On se situe toujours quelque part : le dossier courant. pwd l'affiche. Les trois
raccourcis (~ . ..) reviennent dans toutes les commandes suivantes ; on les fait
manipuler tout de suite dans la VM.
-->

---
layout: default
breadcrumb: Linux
---

# Se déplacer et lister

```bash
cd /var/log      # aller dans un dossier
cd ..            # remonter d'un cran
cd ~             # revenir chez soi (ou juste : cd)
ls -l            # format long : droits, taille, date
ls -a            # montrer aussi les fichiers cachés (.)
ls -la /etc      # on combine, et on vise un dossier
```

<!--
cd pour se déplacer, ls pour regarder. Un fichier dont le nom commence par un
point est caché : c'est une convention (comme .bashrc), pas une protection. On
combine les options (-la) et on peut viser un dossier précis sans s'y rendre.
-->

---
layout: default
breadcrumb: Linux
---

# Lire un fichier texte

```bash
cat /etc/hostname      # affiche tout d'un coup
less /etc/passwd       # feuillette (q pour quitter, / pour chercher)
```

<!--
cat pour les fichiers courts, less pour feuilleter les longs sans saturer
l'écran. Dans less, q quitte et / lance une recherche — les mêmes touches que
dans man et journalctl, qu'on verra ensuite.
-->

---
layout: default
breadcrumb: Linux
---

# Créer, copier, déplacer, supprimer

```bash
mkdir butin              # créer un dossier
touch notes.txt          # créer un fichier vide
cp notes.txt copie.txt   # copier
mv copie.txt butin/      # déplacer (ou renommer)
rm notes.txt             # supprimer un fichier
rm -r butin              # supprimer un dossier et son contenu
```

**⚠️ `rm` ne met pas à la corbeille : il efface, sans annulation. Jamais `rm -rf /` ni rien d'approchant.**

<!--
Les commandes de base du quotidien. Insister sur rm : pas de corbeille, pas
d'annulation ; se méfier surtout de rm -r. Le réflexe de sécurité : lister avec
ls ce qu'on s'apprête à supprimer avant de lancer rm.
-->

---
layout: default
breadcrumb: Linux
---

# Retrouver n'importe quoi

```bash
which nmap               # où est le programme « nmap » ?
find /etc -name "*.conf" # chercher par nom, récursivement
locate auth.log          # recherche instantanée dans un index
```

Sous Ubuntu, `locate` s'installe et son index doit être construit :

```bash
sudo apt install plocate
sudo updatedb
```

<!--
find est plus lent mais toujours exact et présent partout : c'est l'outil du
hacker sur une machine qu'il découvre. locate est instantané mais dépend d'un
index qui peut manquer ou dater. Le 2>/dev/null qu'on verra sur find masque les
erreurs « permission refusée » — redirections à la séance suivante.
-->

---
layout: default
breadcrumb: Linux
---

# Demander de l'aide

```bash
man ls          # le manuel complet (q pour quitter)
ls --help       # l'aide courte, souvent suffisante
```

On ne retient pas les options par cœur. On retient le **nom** de la commande et le réflexe `man`.

<!--
Deux réflexes, toujours disponibles hors ligne, même sur une machine sans
Internet. L'idée clé pédagogique : la mémoire sert à retenir les noms de
commandes, pas leurs dizaines d'options.
-->

---
layout: default
breadcrumb: Linux
---

# À vous — séance 1

- Où êtes-vous ? Combien de fichiers (cachés compris) chez vous ? Quel shell (`echo $0`) ?
- Construisez `labo/cibles` et `labo/outils`, un `notes.txt`, renommez `labo` en `operation`.
- **Chasse au trésor :** retrouvez `drapeau.txt` caché sous `/etc` avec `find`, affichez-le.
- Trouvez `python3`, ouvrez son manuel, notez à quoi sert `-m`.

<!--
Quatre exercices qui rejouent toute la séance : se repérer, créer une
arborescence, chercher avec find (la chasse au trésor demande un drapeau déposé
au préalable sous /etc), et lire un manuel. On vérifie à chaque étape avec ls.
-->

---
layout: section
breadcrumb: Linux
---

# Séance 2 — Texte, filtres et journaux

<!--
Objectifs : rediriger et enchaîner des commandes, filtrer avec grep/cut/sort/
uniq/wc, extraire des colonnes avec awk, remplacer avec sed, interroger les
journaux avec journalctl, et repérer une force brute dans les traces.
-->

---
layout: default
breadcrumb: Linux
---

# Rediriger les sorties

Une commande produit deux sorties : le **résultat** et les **erreurs**.

```bash
ls -l > liste.txt        # écrit le résultat (écrase)
ls -l >> liste.txt       # ajoute à la fin
commande 2> erreurs.txt  # détourne les erreurs
commande 2>/dev/null     # jette les erreurs (le trou noir)
```

<!--
Deux sorties distinctes : standard (le résultat) et erreur (les messages
d'erreur). On les détourne séparément. /dev/null est un fichier spécial qui avale
tout : pratique pour taire les erreurs sans polluer l'écran. On s'en reservira
sur find et dans le scanner Bash.
-->

---
layout: default
breadcrumb: Linux
---

# Le tube : enchaîner les commandes

Le tube `|` envoie la sortie d'une commande dans l'entrée de la suivante.

```bash
cat /etc/passwd | less      # feuilleter un résultat
ls /usr/bin | wc -l         # compter les programmes installés
```

<!--
C'est l'idée centrale de la ligne de commande Unix : de petits outils simples,
combinés. wc -l compte les lignes. À partir d'ici on va intercaler des filtres
entre les tubes pour construire des chaînes de traitement.
-->

---
layout: default
breadcrumb: Linux
---

# Filtrer : `grep`

`grep` ne garde que les lignes qui contiennent un motif — l'outil le plus utilisé du module.

```bash
grep -i Error journal.txt   # -i : ignorer la casse
grep -n sshd journal.txt    # -n : numéro de ligne
grep -v "^#" fichier.conf   # -v : INVERSER (lignes SANS le motif)
```

<!--
Le motif peut être une expression régulière : ^# signifie « commence par # ».
grep -v "^#" affiche donc une config débarrassée de ses commentaires. -i, -n, -v
et -r (récursif) sont les options à connaître ; on les réutilisera sur les
journaux au § 7.
-->

---
layout: default
breadcrumb: Linux
---

# Découper, trier, compter

```bash
cut -d: -f1 /etc/passwd            # champ 1, séparateur « : »
sort noms.txt | uniq               # trier, ôter les doublons
sort ips.txt | uniq -c | sort -rn  # compter, du + fréquent au -
```

<!--
Cette dernière chaîne est un classique de l'analyse de journaux : elle répond à
« quelle adresse revient le plus souvent ? ». uniq ne supprime que les doublons
ADJACENTS, d'où le sort avant. uniq -c compte, sort -rn classe par nombre
décroissant. On réutilise ce patron tel quel au § 7.
-->

---
layout: default
breadcrumb: Linux
---

# `awk`, le couteau suisse des colonnes

`awk` traite chaque ligne comme des champs (`$1`, `$2`…) et pose des **conditions**.

```bash
awk -F: '{print $1, $3}' /etc/passwd    # nom et UID
awk '$9 == 404 {print $7}' acces.log    # URL dont le code HTTP est 404
```

<!--
Là où cut ne sait que découper sur un séparateur simple, awk pose des
conditions : $9 == 404 est une condition, awk n'agit que sur les lignes qui la
vérifient. C'est ce qui le rend précieux pour fouiller un journal — isoler une
erreur, une adresse, une tranche horaire — sans écrire une ligne de Python. On
s'en resservira en partie Défense.
-->

---
layout: default
breadcrumb: Linux
---

# Remplacer : `sed`

```bash
sed 's/ancien/nouveau/' fichier.txt    # la 1re occurrence par ligne
sed 's/ancien/nouveau/g' fichier.txt   # g : toutes les occurrences
```

<!--
sed applique une transformation à un flux de texte ; le plus courant est le
remplacement. Par défaut, sed affiche le résultat sans toucher au fichier :
utile pour nettoyer une sortie avant de la relire.
-->

---
layout: default
breadcrumb: Linux
---

# Les journaux : `journalctl`

Ubuntu utilise **systemd** : les journaux sont centralisés, pas éparpillés en fichiers.

```bash
journalctl -e               # sauter aux événements récents
journalctl -u ssh           # seulement le service SSH
journalctl --since "today"  # depuis ce matin
journalctl -p err           # seulement les erreurs et au-dessus
```

<!--
On ne lit plus des fichiers un par un : journalctl interroge le journal
centralisé. Les messages ont une priorité (de debug, le plus bavard, à emerg, le
plus grave) et une origine (le service). On filtre sur l'une et l'autre pour ne
pas se noyer.
-->

---
layout: default
breadcrumb: Linux
---

# Lire une attaque dans les journaux

Une **force brute** SSH laisse une trace à chaque échec.

```bash
journalctl -u ssh | grep "Failed password" \
  | grep -oE "from [0-9.]+" | sort | uniq -c | sort -rn
```

On garde les échecs, on extrait l'adresse, on compte, on classe.

**⚠️ Un attaquant cherche aussi à effacer ces traces : pour un défenseur, des traces effacées sont un signal d'alerte.**

<!--
De gauche à droite : on garde les échecs, on extrait « from <adresse> », on
compte, on classe. Une adresse avec des centaines d'échecs en quelques minutes
EST l'attaque. Sans aucun outil spécialisé, on vient de faire de la détection —
exactement ce qu'on automatisera en Python en partie Défense. Les techniques
d'effacement des traces ne sont évoquées que pour comprendre l'inverse.
-->

---
layout: default
breadcrumb: Linux
---

# À vous — séance 2

- Les utilisateurs du système (champ 1 de `/etc/passwd`), triés, sans doublon : combien ?
- Afficher une config sans commentaires ni lignes vides (deux `grep -v` enchaînés).
- **Détection :** l'adresse qui a le plus échoué en SSH, avec la chaîne du § 7, maillon par maillon.
- Compter les `error` (toute casse) du jour ; avec `awk`, classer les adresses en erreur 404.

<!--
Cinq exercices condensés : filtrage de /etc/passwd, nettoyage d'une config, la
chaîne de détection SSH (l'enseignant génère des tentatives au préalable),
comptage avec grep -i, et l'exercice awk sur un journal d'accès web fourni. Faire
expliquer chaque maillon des chaînes, c'est là qu'est l'apprentissage.
-->

---
layout: section
breadcrumb: Linux
---

# Séance 3 — Installer des logiciels, monter la panoplie

<!--
Objectifs : mettre à jour et installer avec apt, chercher/retirer/interroger un
paquet, comprendre ce qu'est un dépôt, cloner un outil git, et installer la
panoplie du module. Rappel : Ubuntu, pas Kali — on installe nos outils nous-mêmes,
c'est volontaire, on comprend mieux un outil qu'on a dû chercher et installer.
-->

---
layout: default
breadcrumb: Linux
---

# `apt` : installer et mettre à jour

```bash
sudo apt update              # rafraîchir la LISTE des paquets
sudo apt upgrade             # mettre à jour les LOGICIELS
sudo apt install nmap        # installer
sudo apt search sniffer      # chercher par mot-clé
apt show nmap                # description, version, dépendances
```

<!--
Un paquet est un logiciel prêt à installer, avec ses dépendances, vérifié par la
distribution. Ne pas confondre update (la liste de ce qui existe) et upgrade (les
logiciels eux-mêmes) ; on fait toujours update avant d'installer. sudo exécute en
administrateur : installer modifie le système. On reverra sudo en Post-exploitation.
-->

---
layout: default
breadcrumb: Linux
---

# Les dépôts : d'où viennent les paquets

`apt` interroge des **dépôts** de confiance (`/etc/apt/sources.list`). Chaque paquet est signé.

Ajouter un dépôt, c'est accorder une **confiance totale** à celui qui le tient : il pourra installer ce qu'il veut. On n'en ajoute un que si on sait à qui il est.

<!--
apt ne télécharge pas au hasard : il refuse une signature invalide. L'idée clé
de sécurité : un dépôt ajouté a les pleins pouvoirs sur la machine. C'est le même
raisonnement de confiance qu'on retrouvera pour les sources git et les
bibliothèques pip.
-->

---
layout: default
breadcrumb: Linux
---

# `git` : un outil qui n'est pas en paquet

Beaucoup d'outils de sécurité vivent sur des forges comme GitHub.

```bash
git clone https://github.com/exemple/outil.git
cd outil
less README.md        # TOUJOURS lire avant de lancer
```

**⚠️ Un dépôt git est du code écrit par un inconnu : on lit le README (et idéalement le code) avant de l'exécuter.**

<!--
Tous les outils ne sont pas empaquetés dans apt ; git clone récupère le code
source. Dans le laboratoire isolé, le risque est contenu — c'est justement
l'endroit pour prendre le réflexe de lire avant de lancer, qui vaudra sur une
vraie machine.
-->

---
layout: default
breadcrumb: Linux
---

# La panoplie du module

```bash
sudo apt install nmap netcat-openbsd tcpdump \
  wireshark john hydra aircrack-ng git curl
nmap --version        # vérifier qu'un outil est là
```

`nmap` reconnaissance · `netcat`/`tcpdump`/`wireshark` réseau · `john` mots de passe · `hydra` en ligne · `aircrack-ng` Wi-Fi.

<!--
Un seul apt install monte les outils des parties suivantes. On demande la version
pour vérifier la présence. TODO (enseignant) : wireshark pose la question « les
non-root peuvent-ils capturer ? » — valider en salle ; hydra et aircrack-ng
peuvent être réservés à leurs séances pour alléger l'install ; vérifier les noms
de paquets exacts sur la version d'Ubuntu de la salle.
-->

---
layout: default
breadcrumb: Linux
---

# Python : `apt` ou `pip` ?

Les bibliothèques Python (scapy, requests…) ne s'installent **pas** avec `apt`, mais avec `pip`, dans un **environnement virtuel**.

Outils système → `apt`. Bibliothèques Python → `pip`.

<!--
Ubuntu refuse d'ailleurs pip en dehors d'un environnement virtuel. On verra tout
cela à la première séance de Python ; ici on retient seulement la frontière
apt / pip, pour éviter la confusion la plus courante.
-->

---
layout: default
breadcrumb: Linux
---

# À vous — séance 3

- Mettre à jour la liste, installer `tree`, afficher votre dossier perso, le retirer.
- Chercher un paquet dont la description contient « password », afficher sa description sans l'installer.
- Installer la panoplie, puis une ligne qui affiche les versions de `nmap`, `hydra`, `aircrack-ng` (`;`).
- Ouvrir `sources.list` : pourquoi serait-il imprudent d'ajouter un dépôt trouvé sur un forum ?

<!--
Quatre exercices : cycle complet install/usage/retrait avec tree, recherche et
apt show, enchaînement de commandes avec « ; », et lecture critique des dépôts
déclarés. Le dernier fait verbaliser le raisonnement de confiance du § 2.
-->

---
layout: section
breadcrumb: Linux
---

# Séance 4 — Processus, services et environnement

<!--
Objectifs : lister et interpréter les processus, les mettre en arrière-plan /
arrêter, piloter les services avec systemctl, repérer ceux qui exposent le
réseau, lire et modifier les variables d'environnement dont le PATH, et
comprendre comment un PATH mal réglé devient une faille.
-->

---
layout: default
breadcrumb: Linux
---

# Les processus

Un **processus** est un programme en exécution ; chacun a un numéro, le **PID**.

```bash
ps aux              # tous les processus (utilisateur, conso)
ps aux | grep ssh   # ne garder que ceux liés à ssh
top                 # vue vivante, triée par charge
```

<!--
ps aux est un réflexe du hacker sur une machine qu'il découvre : quels services
tournent, sous quel utilisateur, avec quels arguments — un mot de passe passé en
argument y serait visible de tous. top donne la vue vivante pour repérer ce qui
consomme.
-->

---
layout: default
breadcrumb: Linux
---

# Maîtriser un processus

```bash
./scan.sh &     # lancer en arrière-plan
jobs            # lister les tâches du terminal
fg              # ramener au premier plan
kill 1337       # demander l'arrêt du PID 1337
kill -9 1337    # le forcer (dernier recours)
```

<!--
& rend la main tout de suite. Ctrl+C interrompt le processus au premier plan ;
Ctrl+Z le suspend (reprise par fg ou bg). kill -9 est le dernier recours, il ne
laisse pas le programme se fermer proprement. On mettra un scan long en
arrière-plan pour continuer à travailler.
-->

---
layout: default
breadcrumb: Linux
---

# Les services avec `systemctl`

Un **service** (*daemon*) tourne en permanence : SSH, web, base de données…

```bash
systemctl status ssh              # actif ? depuis quand ?
sudo systemctl start ssh          # démarrer / stop / restart
sudo systemctl enable ssh         # au prochain boot (disable : plus)
systemctl list-units --type=service --state=running
```

<!--
Sous Ubuntu, on pilote les services avec systemctl. status donne l'état et les
dernières lignes de journal ; enable/disable gèrent le démarrage au boot.
list-units montre ce qui tourne vraiment. On distingue bien « démarrer
maintenant » (start) et « démarrer à chaque boot » (enable).
-->

---
layout: statement
breadcrumb: Linux
---

# Chaque service qui écoute est une porte

<!--
Lien avec la sécurité. La question du défenseur : « ai-je besoin de ce service ? » ;
celle de l'attaquant : « quels services sont ouverts ? ». On croisera systemctl
status avec le scan de ports de la séance suivante et ss -tlnp (partie 3) : la
même réalité vue de l'intérieur et de l'extérieur. Un service inutile oublié, avec
sa config par défaut ou un mot de passe d'usine, est une porte d'entrée classique.
Réduire la surface d'attaque, c'est d'abord désactiver ce qui ne sert pas.
-->

---
layout: default
breadcrumb: Linux
---

# Les variables d'environnement

```bash
env               # toutes les variables
echo $HOME        # la valeur d'une variable
echo $PATH        # où le shell cherche les programmes
export CIBLE=192.168.56.10   # héritée par les programmes lancés
```

<!--
Le shell garde des variables qui décrivent la session. Une variable locale
(cible=...) reste dans le shell ; export la transforme en variable
d'environnement, héritée par les programmes. Pour qu'elle persiste d'une session
à l'autre, on l'ajoute à ~/.bashrc, lu à chaque ouverture de terminal.
-->

---
layout: default
breadcrumb: Linux
---

# Le `PATH`, et pourquoi c'est une cible

Le shell exécute le **premier** programme trouvé dans les dossiers du `PATH`, **dans l'ordre**.

```bash
# DÉMONSTRATION EN LABO SEULEMENT
echo -e '#!/bin/bash\necho "piégé !"; /bin/ls "$@"' > ~/piege/ls
chmod +x ~/piege/ls
export PATH=~/piege:$PATH    # le piège EN TÊTE
ls                           # exécute le faux ls
```

**⚠️ À faire uniquement dans la VM, et annuler en fermant le terminal.**

<!--
En tapant ls, on exécuterait le faux ls placé avant /bin dans le PATH — avec ses
propres droits. C'est une vraie technique d'élévation de privilèges : un PATH qui
contient un dossier modifiable par n'importe qui est une faille. Côté défense, on
s'assure que le PATH, surtout celui de root, ne contient que des dossiers
protégés. Le PATH modifié n'existe que pour la session : fermer le terminal annule.
-->

---
layout: default
breadcrumb: Linux
---

# À vous — séance 4

- `sleep 120`, suspendre (`Ctrl+Z`), renvoyer en arrière-plan (`bg`), retrouver, `kill`.
- SSH tourne-t-il ? La commande qui répond, la ligne qui l'indique. L'arrêter, vérifier, relancer.
- Afficher le `PATH` : combien de dossiers ? L'un est-il modifiable par un utilisateur normal ?
- **Démonstration :** reproduire le piège du § 5, expliquer pourquoi l'ordre le rend possible.
- **Surface d'attaque :** services en cours ; pour trois, écoutent-ils le réseau, lesquels désactiver ?

<!--
Cinq exercices : contrôle du cycle de vie d'un processus, pilotage du service
SSH, audit du PATH (ls -ld sur chaque dossier), reproduction du piège, et analyse
de surface d'attaque. Les deux derniers préparent directement la séance scanner
et la partie Reconnaissance.
-->

---
layout: section
breadcrumb: Linux
---

# Séance 5 — Bash : premier scanner de ports

<!--
Objectifs : écrire, rendre exécutable et lancer un script Bash ; utiliser
variables, arguments, conditions et boucles ; écrire un scanner de ports
élémentaire ; planifier avec cron.
-->

---
layout: statement
breadcrumb: Linux
---

# On ne scanne que les cibles du laboratoire

<!--
⚠️ Scanner une machine qu'on n'a pas le droit de toucher est une tentative
d'intrusion (Code pénal art. 323-1, 323-7) — revoir le cours sur le cadre. Le
scanner qu'on écrit aujourd'hui ne vise QUE les cibles du labo isolé. On le
rappelle avant la première ligne de code.
-->

---
layout: default
breadcrumb: Linux
---

# Un script : une suite de commandes

Première ligne, le **shebang** : quel interpréteur exécute le fichier.

```bash
#!/bin/bash
echo "Bonjour, hackers !"
```

```bash
chmod +x bonjour.sh
./bonjour.sh
```

<!--
Un script Bash contient les commandes qu'on taperait à la main. Le shebang dit
quel interpréteur l'exécute. chmod +x le rend exécutable. Le ./ est nécessaire :
sans lui, le shell chercherait le fichier dans le PATH (revoir la séance 4) et ne
le trouverait pas.
-->

---
layout: default
breadcrumb: Linux
---

# Variables, arguments, saisie

```bash
cible="192.168.56.10"          # pas d'espace autour du =
echo "Premier argument : $1"   # $1, $2… : les arguments
echo "Nombre d'arguments : $#"
read -p "Quelle cible ? " rep  # demander à l'utilisateur
```

<!--
Lancé par ./script.sh 80 443, $1 vaut 80 et $2 vaut 443. Les arguments rendent un
script réutilisable sans le modifier. Attention au piège classique : pas
d'espace autour du = dans une affectation Bash.
-->

---
layout: default
breadcrumb: Linux
---

# Conditions et boucles

```bash
if [ "$1" = "" ]; then
  echo "Usage : $0 <cible>"    # $0 : le nom du script
  exit 1
fi

for port in 22 80 443; do
  echo "On regarde le port $port"
done
```

<!--
Le test [ ... ] évalue une condition ; exit 1 arrête le script avec un code
d'erreur. La boucle for répète un bloc pour chaque valeur d'une liste — c'est
elle qui va balayer les ports dans le scanner.
-->

---
layout: default
breadcrumb: Linux
---

# Notre premier scanner de ports

Bash ouvre une connexion via `/dev/tcp/<hôte>/<port>` ; si elle réussit, le port est **ouvert**.

```bash
cible="$1"
for port in 22 80 443 3306 8080; do
  if timeout 1 bash -c "echo > /dev/tcp/$cible/$port" 2>/dev/null; then
    echo "port $port : OUVERT"
  fi
done
```

<!--
On a reconstruit en dix lignes le principe de nmap : tenter une connexion sur une
liste de ports et signaler ceux qui répondent. nmap fait cela en mieux (plus
vite, plus discrètement, en identifiant le service) — mais on sait maintenant ce
qu'il fait sous le capot. On le refera en Python, en plus solide. Idée clé : un
port ouvert est un service qui écoute (revoir systemctl status). Le scan, c'est
la reconnaissance, première étape de la kill chain.
-->

---
layout: default
breadcrumb: Linux
---

# Planifier avec `cron`

```bash
crontab -e        # ouvrir sa table de tâches
```

```
# min heure jour mois jsem   commande
  0   3    *    *    *       /home/etudiant/scan.sh 192.168.56.10
```

<!--
cron exécute des commandes à intervalle régulier. Cinq champs de temps (minute,
heure, jour du mois, mois, jour de la semaine), puis la commande. L'exemple lance
le scan chaque nuit à 3 h. cron est à double tranchant : outil du défenseur pour
des vérifications régulières, et cachette classique de l'attaquant qui y planque
une tâche de reconnexion. Inspecter les tâches planifiées fait partie de
l'analyse d'une machine compromise.
-->

---
layout: default
breadcrumb: Linux
---

# À vous — séance 5

- `salut.sh <prénom>` → « Bonjour <prénom> » ; sans argument, mode d'emploi puis `exit 1`.
- Scanner avec la **liste de ports en arguments** (`./scan.sh 192.168.56.10 22 80 443`).
- Lancer le scanner sur une cible du labo : quels ports ouverts ? Quel service derrière chacun ?
- Une ligne `cron` qui exécute le scanner toutes les 15 min dans un journal ; expliquer les cinq champs.

<!--
Quatre exercices : un script avec garde d'usage, la généralisation du scanner via
"$@" (boucler en sautant le premier argument), l'usage réel contre une cible du
labo avec interprétation des ports, et l'écriture d'une ligne cron commentée. On
verbalise les cinq champs de temps.
-->
