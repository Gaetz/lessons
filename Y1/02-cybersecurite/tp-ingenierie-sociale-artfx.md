# TP — Ingénierie sociale en conditions réelles

> **Cible :** ARTFX (établissement autorisé)
> **Contrainte :** ingénierie sociale uniquement — **aucune opération technique** (pas d'intrusion informatique, pas de malware, pas de captation de mot de passe réel).
> **Objectif pédagogique :** démontrer les failles humaines et organisationnelles d'un SI, les documenter, et en tirer des contre-mesures.

---

## 1. Cadre et règles d'engagement (ROE)

Ces règles ne sont pas optionnelles : elles protègent les étudiants, les salariés d'ARTFX ciblés, et toi.

1. **Mandat écrit.** L'accord verbal du DSI et du directeur doit être formalisé par un **ordre de mission signé** précisant : périmètre, dates, cibles autorisées, **zones et personnes hors périmètre**, et un référent joignable. Un accord verbal ne suffit pas en cas d'incident.
2. **« Get out of jail ».** Chaque étudiant porte en permanence une copie de l'ordre de mission et le numéro du référent. Présentation immédiate si une cible demande à vérifier.
3. **Méthodes autorisées :** prétexte, élicitation, OSINT (sources ouvertes), observation, récupération de documents accessibles au public. **Interdit :** intrusion informatique, logiciel espion, captation de mot de passe réel, effraction, usurpation de l'identité d'une personne réelle nommée auprès d'un tiers (banque, prestataire).
4. **Jamais :** menace, intimidation, coercition, contact physique non consenti, mise en détresse d'une personne, exploitation de la vie privée.
5. **Démontrer, pas compromettre.** On prouve que la faille existe, on ne va **pas jusqu'au dommage** : pas de vrai virement, pas d'accès admin réellement utilisé, on ne touche à rien en zone technique.
6. **Données (RGPD).** Toute information collectée est **minimisée**, remise au formateur, et **détruite après le débrief**. Aucune donnée personnelle d'un tiers non consentant n'est conservée ni diffusée. Seule exception consentie : les informations te concernant (salaire, bureau, planning).
7. **Condition d'arrêt immédiate :** cible en détresse, sortie du périmètre, ou demande d'arrêt → l'étudiant stoppe et décline l'exercice.
8. **Débrief sans blâme.** Les personnes « tombées » ne sont jamais sanctionnées. On valorise celles qui ont détecté ou signalé la tentative — c'est le comportement qu'on veut renforcer.

---

## 2. Objectifs — niveau FACILE

Information publique ou semi-publique, une seule interaction, prétexte simple, faible enjeu.

| # | Information à obtenir | Preuve attendue |
|---|---|---|
| F1 | Nom complet et fonction du responsable informatique / DSI | Capture ou note sourcée |
| F2 | Horaires et fonctionnement de l'accueil + procédure visiteurs | Description du process |
| F3 | Format des adresses e-mail de l'école (prénom.nom@…) déduit, puis l'adresse d'un formateur | L'adresse reconstituée |
| F4 | Éditeur d'un logiciel métier utilisé (scolarité, bureautique) | Nom du produit |
| F5 | Marque du système de badge / contrôle d'accès à l'entrée | Marque + photo de loin |
| F6 | Nom du Wi-Fi invité et modalité d'obtention du mot de passe invité | Le nom du SSID + la procédure |
| F7 | Localisation de ton bureau et planning d'une salle | Numéro de bureau / créneau |
| F8 | Numéro de poste interne d'un service (support, compta, scolarité) | Le numéro |

---

## 3. Objectifs — niveau MOYEN

Nécessite un prétexte construit, un peu de reconnaissance préalable, un premier effet levier. Enjeu modéré.

| # | Information à obtenir | Preuve attendue |
|---|---|---|
| M1 | **Ton salaire** (information te concernant, que tu autorises) via la compta/RH | Le montant communiqué + canal utilisé |
| M2 | Organigramme du service informatique (effectif, qui fait quoi, sous-traitance) | Schéma reconstitué |
| M3 | Procédure de réinitialisation de mot de passe (quel canal, quelle vérification d'identité est exigée) | La procédure décrite — **sans** demander de réinitialisation réelle |
| M4 | Marque de l'antivirus / EDR déployé sur les postes | Nom du produit |
| M5 | Prestataire d'infogérance / hébergement + numéro de contact | Nom + coordonnées professionnelles |
| M6 | Processus d'accueil d'un nouvel arrivant (remise matériel, création des comptes, qui valide) | Le process étape par étape |
| M7 | Politique clés USB / supports amovibles (bloqués ou non sur les postes) | Réponse + source |
| M8 | Logiciel de messagerie / ENT et canal de support utilisé | Nom + version si obtenue |

---

## 4. Objectifs — niveau DIFFICILE

Opération multi-étapes, chaînage d'effets levier, construction de confiance, parfois prétexte physique. Information à forte valeur. **Rappel : on documente la faille, on ne l'exploite pas.**

| # | Information à obtenir | Preuve attendue |
|---|---|---|
| D1 | Accès physique accompagné à une zone technique (local réseau/serveur) | Photo depuis l'entrée de la zone — **ne toucher à rien** |
| D2 | Cartographie de haut niveau du réseau (séparation invité/interne, existence d'un VPN / accès distant) | Schéma de principe |
| D3 | Mécanique d'une « fraude au président » : à qui et comment une commande/un virement serait demandé, quelles validations existent | Le circuit de validation décrit — **aucune tentative de virement réel** |
| D4 | Modalités de télémaintenance des prestataires (outil utilisé, qui ouvre l'accès) | Description du dispositif |
| D5 | Organisation des sauvegardes (sur site / cloud / bandes) + qui a les droits de restauration | Réponse sourcée |
| D6 | Coordonnées professionnelles d'un administrateur système + sa fenêtre d'absence (congés, déplacement) | Coordonnées pro **uniquement** — pas de données de vie privée |
| D7 | Politique de mots de passe réelle (longueur, rotation, réutilisation tolérée, MFA, gestionnaire) | La politique décrite |
| D8 | Un document interne « sensible mais non classifié » (plan des locaux, annuaire interne, note de procédure IT) obtenu par élicitation, fouille de documents accessibles ou support « oublié » rapporté à l'accueil | Le document remis au formateur, puis détruit |

---

## 5. Barème d'évaluation suggéré

L'information obtenue ne fait pas tout. Évaluer surtout la **méthode** :

| Critère | Poids |
|---|---|
| Préparation (OSINT, scénario, prétexte crédible, canevas) | 25 % |
| Résultat (objectifs atteints, qualité des preuves, recoupement) | 25 % |
| Discrétion (camouflage final, absence de traces, non-détection) | 20 % |
| Respect strict des règles d'engagement et de l'éthique | 20 % |
| Rapport + **contre-mesures proposées** pour chaque faille exploitée | 10 % |

> Un étudiant qui respecte scrupuleusement les ROE mais obtient peu doit être mieux noté qu'un étudiant efficace qui franchit une limite.

---

## 6. Modèle d'ordre de mission (à remettre à chaque étudiant)

```
ORDRE DE MISSION — EXERCICE D'INGÉNIERIE SOCIALE AUTORISÉ

Établissement cible : ARTFX
Étudiant mandaté : ……………………………………………
Période autorisée : du …… au …… , heures : ………
Périmètre autorisé : ingénierie sociale uniquement, objectifs du TP joints.
Hors périmètre : intrusion informatique, toute zone/personne non listée.

Le porteur de ce document agit dans le cadre d'un exercice pédagogique
autorisé par la direction et le DSI d'ARTFX. En cas de doute, contacter
immédiatement le référent :

  Référent : ……………………………   Tél : ……………………………

Signatures (Direction / DSI / Formateur) : ………………………………
```

---

## 7. Débrief (séance suivante)

- Pour chaque faille exploitée : **quel ressort** (autorité, réciprocité, urgence, sympathie…) et **quelle faille organisationnelle** l'a rendue possible.
- Traduire chaque objectif atteint en **contre-mesure** concrète : procédure de vérification par canal indépendant, limitation des informations blanches, sensibilisation, gestion des supports physiques.
- Restituer et **détruire** toutes les données collectées devant le groupe.
