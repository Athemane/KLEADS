# Feuille de route

Les sprints sont des étapes techniques, sans calendrier promis. Les statuts ci-dessous décrivent le dépôt après Prototype 003. Un build ou pluginval ne constitue pas un test de compatibilité DAW.

## Sprint 01 — Fondations de build — En cours de validation CI

- CMake construit le cœur, le VST3 et le Standalone ; JUCE est épinglé sur 9.0.7. La matrice active contient Windows x64, macOS Intel et macOS Apple Silicon. Linux est temporairement désactivé.
- **DoD :** un run CI réussi pour chacun des trois runners actifs, avec configuration, build et CTest réussis ; journaliser séparément le résultat pluginval 1.0.4. Les étapes pluginval sont actuellement `continue-on-error`, donc leur statut n’est pas garanti par le résultat du job.

## Sprint 02 — Validation du transport MIDI — À faire

- Tester séparément FL Studio, Ableton Live et Reaper.
- **DoD :** une ligne par combinaison réellement testée dans `PLUGIN_COMPATIBILITY.md`, avec versions complètes, OS, format, étapes et résultat observé. Les lignes actuelles restent « Non testé ».

## Sprint 03 — Modèle de notes — Terminé pour le prototype

- Modèle `Note` en ticks entiers, à 960 ticks par noire, avec durée, pitch, vélocité et canal.
- **DoD :** `CoreTests` couvre PPQ, durée positive et bornes de note MIDI ; `kleads.core` passe sous CTest sur le build macOS Apple Silicon. Le module Theory est couvert séparément au Sprint 04.

## Sprint 04 — Théorie musicale — Terminé pour Prototype 003 (validation locale macOS)

- `Source/Core/Theory` fournit les noms de classes de hauteur, les six gammes partagées avec `MidiGenerator`, les intervalles, les transpositions, huit qualités d’accord avec renversements et la résolution de triades diatoniques depuis des degrés romains.
- `MidiGenerator` lit les définitions de gammes du module Theory. Un test de caractérisation compare la séquence de notes, durées, vélocités et canaux à la sortie seedée antérieure.
- **DoD :** `kleads.theory` passe sous CTest et vérifie les 12 classes avec deux écritures, six tables de gammes, bornes MIDI, huit qualités et tous leurs renversements, `I-V-vi-IV`, degrés invalides et définitions non heptatoniques ; `kleads.core` passe avec la séquence seedée de référence. Ces deux tests ont été exécutés localement sur macOS Apple Silicon.
- **Limite :** les progressions acceptent des triades diatoniques, jusqu’à 16 degrés. Les progressions avec accords de septième ne sont pas incluses dans cette syntaxe.

## Sprint 05 — Premier générateur — Terminé pour le prototype

- `MidiGenerator` génère un pattern monophonique déterministe avec seed `uint32_t`, marche sur les degrés, grille de doubles-croches et gate inférieur à la grille.
- **DoD :** `CoreTests` compare deux générations de même seed et vérifie gamme, intervalle MIDI, durée positive, grille et absence de chevauchement.

## Sprint 06 — Interface de génération — Prototype livré

- L’éditeur contient les contrôles tonique, gamme, mesures, densité, seed, verrouillage de seed, Generate, Test C4, Save `.mid` et glisser-déposer.
- **DoD :** les cibles JUCE compilent l’éditeur ; `CoreTests` vérifie qu’une valeur FR et EN existe pour chaque identifiant de chaîne actuellement déclaré. L’interaction dans un DAW reste à valider au Sprint 02.

## Sprint 07 — Piano roll miniature — À faire

- Concevoir l’édition de notes conformément à une spécification dédiée.
- **DoD :** tests couvrent création, suppression, déplacement, redimensionnement et hauteur ; les données résultantes respectent les invariants du modèle.

## Sprint 08 — Export MIDI — Implémenté, glisser-déposer DAW à valider

- `MidiExport` prépare les données et `JuceMidiFileWriter` écrit le fichier. L’éditeur utilise un fichier temporaire `Kleads_<seed>.mid` pour le glisser-déposer.
- **DoD :** `JuceMidiExportTests` relit un fichier et vérifie 960 PPQ, tempo, signature 4/4, note-on et note-off ; il vérifie aussi qu’un export plus court remplace l’ancien contenu. Le glisser-déposer doit être observé et consigné dans chaque DAW concerné.

## Sprint 09 — Préécoute — À faire

- Étudier et intégrer le moteur sonore de préécoute sans couplage aux données exportées.
- **DoD :** le chemin audio est testé sur fréquences/états définis, aucune opération fichier n’a lieu dans `processBlock`, et une mesure documentée respecte le budget CPU fixé avant implémentation.

## Sprint 10 — Générateurs avancés — À faire

- Spécifier puis ajouter contre-mélodies, arpèges, accords et génération guidée.
- **DoD :** chaque générateur possède des tests dédiés et une seed testable ; les sorties respectent les invariants du modèle.

## Sprint 11 — Presets et internationalisation — Partiel

- Les chaînes du panneau minimal existent en français et en anglais. La sauvegarde et le chargement de presets ne sont pas implémentés.
- **DoD :** aller-retour sauvegarde/chargement vérifié pour un preset ; chaque chaîne affichée possède les deux entrées FR et EN ou un fallback documenté.

## Sprint 12 — Préparation à la distribution — À faire

- Vérifier dépendances/licences, builds et exigences de signature/notarisation.
- **DoD :** inventaire de licences daté, builds reproductibles pour les plateformes retenues, validation de chaque paquet et documentation des prérequis de signature. La licence JUCE (AGPLv3 ou commerciale) doit être tranchée avant toute distribution.

## Réactivation de la CI Linux

Le job Linux a été retiré temporairement de `strategy.matrix`. Les étapes Linux `apt-get`, Xvfb et pluginval restent conditionnées par `runner.os == 'Linux'`. Le paquet `libcurl4-openssl-dev` a été ajouté, mais le build échoue encore à l’étape **Build plugin and tests** ; la cause exacte n’a pas été analysée.

Pour réactiver le job, remettre l’entrée Ubuntu 22.04 dans la matrice avec `configure_extra: ""`, garder les étapes Linux conditionnelles, puis examiner le log complet de build avant de déclarer le job vert. Aucun support Linux universel n’est revendiqué.
