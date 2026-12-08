# Répartition des tests Flight Warning

Chaque personne prend **quatre lots de tests**, soit **8 points de charge estimée**. Un lot peut contenir plusieurs cas paramétrés. La charge tient compte des entrées à préparer, des assertions et de l’isolation des fichiers ou du binaire.

## Règle d’attribution

L’auteur du code vérifié peut relire les tests, et une autre personne les écrit. Pour un test d’intégration, on applique la règle aux comportements que le test vérifie explicitement. Les modules traversés servent à exécuter le scénario. Si le propriétaire d’un lot contribue ensuite au code qu’il doit vérifier, échangez ce lot contre un lot de charge comparable avec une personne éligible.

| Comportement | Auteur d’après l’historique Git | Commits de référence |
|---|---|---|
| Boucle principale et choix initial du rôle | Svartorm | `a49df3e`, `caffa97` |
| Écriture des journaux FW1 et FW2 | Claudia Maston | `3724e5f` |
| Décodage des champs et affichage des actions | Romuald | `02202f4`, `5aa7810` |
| Lecture des trames et confirmation des messages et erreurs | ak0n1x | `56a4a97`, `f83cdb3`, `0cfb857` |

Dolovan n’a écrit aucun code applicatif selon la répartition fournie. L’inventaire est basé sur la branche `feat/testsuite` au commit `c65fca3` et sur l’historique des branches disponibles localement.

## Tests à écrire

| Personne | Lot | Vérifications attendues | Charge |
|---|---|---|---:|
| **Claudia Maston** | Décodage nominal | Vérifier les champs et les trois octets ASCII sur l’exemple `CAB / TEXT / INF / Hi!`, puis paramétrer les codes valides d’équipement, d’action et de catégorie. REQ 002-002 à 002-007. | 2 |
| Claudia Maston | Décodage des codes d’erreur | Vérifier les retours du décodeur avec un champ équipement, action ou catégorie à zéro, ainsi qu’avec une destination `NULL`. | 1 |
| Claudia Maston | Sorties des actions | Capturer la sortie de `output_action` pour chaque équipement et chacun des sept masques d’action valides, avec au moins un cas à trois actions. REQ 001-002 et 002-005. | 3 |
| Claudia Maston | Catégories et branches d’affichage restantes | Vérifier les sorties `INF`, `ALE`, `ALA` et les branches d’erreur ou de code inconnu de `output_action`. REQ 001-003 et 002-006. | 2 |
| **Svartorm** | Ouverture et rôles des journaux | Vérifier que les fichiers de FW1 et FW2 sont distincts et que les lignes de rôle sont écrites dans le fichier attendu. Couvrir un numéro de FW invalide et un échec d’ouverture dans un dossier de test. REQ 005-002 et 005-006. | 2 |
| Svartorm | Formats des messages | Comparer les lignes complètes `TRACE` et `ACTION`, avec une action combinée et un texte de trois octets. REQ 002-008 et 004-001. | 2 |
| Svartorm | Formats des événements | Vérifier `ERR` pour les compteurs 1 et 10, la ligne de fin et la trace de réinitialisation. REQ 004-004, 004-005 et 005-007. | 2 |
| Svartorm | Entrées invalides du logger | Couvrir un fichier ou un message `NULL`, un rôle invalide et chaque champ de message à zéro ou hors plage. Vérifier qu’aucune ligne n’est ajoutée. | 2 |
| **Romuald** | Seuils des messages ordinaires | Vérifier la confirmation à 1, 3 et 5 événements, l’absence de confirmation avant chaque seuil et le redémarrage du comptage après confirmation. REQ 003-001 à 003-003. | 2 |
| Romuald | Continuité et égalité exacte | Entrelacer deux équipements, puis changer un bit chez un même équipement pour vérifier la remise à zéro de sa série. REQ 003-004 et 003-005. | 2 |
| Romuald | Entrées et états du module de confirmation | Vérifier l’initialisation, l’indépendance de deux états et le rejet des équipements et catégories hors domaine. | 2 |
| Romuald | Compteur d’erreurs bus | Vérifier le seuil de dix avec des charges utiles différentes, le rejet d’un en-tête non nul, la saturation du compteur et sa remise à zéro. REQ 004-002, 004-003 et 005-007. | 2 |
| **ak0n1x** | Choix initial du rôle | Tester `check_active_fw` avec et sans le fichier indicateur, dans un répertoire temporaire. | 2 |
| ak0n1x | Démarrage du binaire | Vérifier que FW1 et FW2 ouvrent leurs journaux respectifs et que leurs premières lignes portent les bons rôles. REQ 005-002 et 005-006. | 2 |
| ak0n1x | Routage des réceptions | Envoyer plusieurs trames valides au binaire et comparer l’ordre des lignes `TRACE` dans les deux journaux. REQ 002-001, 002-008 et 005-001. | 2 |
| ak0n1x | Routage des actions | Avec une information valide, vérifier que les deux FW tracent la réception et que seule l’instance active écrit `ACTION`. REQ 004-001 et 005-003. | 2 |
| **Dolovan** | Lecture des trames | Couvrir une trame valide, deux trames successives, la dernière ligne sans saut de ligne, une trame trop longue et la fin d’entrée. REQ 002-001 et 002-002. | 2 |
| Dolovan | Première panne et relais | Injecter dix erreurs bus avec des charges utiles différentes. Vérifier que FW1 écrit sa ligne de fin à la dixième erreur, cesse d’écrire, et que FW2 trace la prise de relais. REQ 004-002 à 004-005 et 005-004. | 2 |
| Dolovan | Arrêt après la seconde panne | Après le relais, provoquer la panne de FW2. Vérifier sa dernière ligne de log et la fin du processus. REQ 004-004 et 005-005. | 2 |
| Dolovan | Réinitialisation en fonctionnement | Envoyer `0xFFFFFFFF` avant la dixième erreur. Vérifier que le FW actif recommence son comptage et que le FW passif journalise la demande de réinitialisation. REQ 005-007. | 2 |

## Ordre de réalisation et couverture

1. **Commencer par les tests de modules.** Le décodage, le logger, la confirmation, la réception et le choix de rôle peuvent être testés aujourd’hui. Pour les ajouter à Criterion, lier les objets instrumentés des modules concernés au lanceur de tests, en gardant `main.c` dans le binaire applicatif.
2. **Ajouter les scénarios d’intégration à mesure que le programme est raccordé.** Les tests de démarrage, de routage, de relais et de réinitialisation doivent passer par le binaire et comparer les sorties ou les journaux dans un dossier temporaire par scénario. Les deux tests existants de trame courte et de caractère non binaire restent dans `tests/test_application.c`. Le lot de Dolovan complète ces cas avec les branches de lecture encore absentes.
3. **Vérifier après chaque lot.** Lancer `make test`, puis `make coverage-html`. Ouvrir `build/coverage-html/index.html` et regarder les lignes et les branches qui restent à parcourir dans le code applicatif. Donner la priorité aux branches qui correspondent à une exigence du PDF et ajouter un cas qui vérifie le résultat observable. Les seuils de confirmation, les chemins d’erreur et les deux changements d’état du FW sont à couvrir en priorité.

Source des exigences et des exemples de traces. [Flight Warning Specification](FlightWarningSpecification.pdf)
