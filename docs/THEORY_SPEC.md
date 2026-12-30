# Spécification du moteur de théorie

## Portée

Le module `Source/Core/Theory` est du C++17 sans JUCE. Il fournit des données et calculs musicaux ; `PluginProcessor` ne l’appelle pas depuis `processBlock`. Les six gammes déjà utilisées par `MidiGenerator` ont une seule définition canonique dans ce module. Le générateur conserve son API `core::Scale` et son ordre de tirage.

## Tonalités et noms

- Les classes de hauteur sont `C` à `B`, codées de 0 à 11 ; `C` vaut 0.
- Une tonalité associe une classe de hauteur et un choix d’affichage dièse ou bémol.
- Les noms renvoyés sont des étiquettes de notation, pas des chaînes d’interface traduites. Le jeu dièse est `C, C#, D, D#, E, F, F#, G, G#, A, A#, B`; le jeu bémol est `C, Db, D, Eb, E, F, Gb, G, Ab, A, Bb, B`. Les notes naturelles gardent le même nom dans les deux choix.
- Une valeur d’énumération hors de sa plage est invalide ; une fonction de nom retourne une chaîne vide pour une classe de hauteur invalide.

## Gammes

Les gammes intégrées restent, dans le même ordre de degrés et avec les mêmes demi-tons, mineure, phrygienne, mineure harmonique, phrygienne dominante, dorienne et majeure. Elles ont chacune sept degrés et commencent à l’unisson (0) dans l’octave. Une définition avec un nombre de degrés différent de sept, des offsets hors de 0–11, des doublons ou un ordre non croissant est invalide. Aucune gamme supplémentaire n’est ajoutée ici.

## Intervalles et transposition

- Les hauteurs reçues sont des numéros de note MIDI entiers entre 0 et 127 inclus.
- L’intervalle entre deux hauteurs est signé : `destination - source`, en demi-tons.
- Une hauteur source invalide ou un résultat de transposition hors de 0–127 produit un échec. La transposition ne replie pas et ne tronque pas la hauteur.

## Accords et renversements

Les qualités disponibles sont les triades majeure (0, 4, 7), mineure (0, 3, 7), diminuée (0, 3, 6), augmentée (0, 4, 8), puis maj7 (0, 4, 7, 11), m7 (0, 3, 7, 10), 7 (0, 4, 7, 10) et m7b5 (0, 3, 6, 10).

La racine est un numéro de note MIDI. Le renversement 0 conserve l’ordre fondamental ; chaque renversement suivant place la note la plus basse une octave plus haut. Le renversement doit être inférieur au nombre de notes. Si une note résultante dépasse 127, l’accord échoue au lieu d’être tronqué. Toute sortie est remise à zéro sur échec.

## Progressions romaines

- L’entrée est une suite de degrés `I` à `VII`, séparés par des tirets ; les espaces autour d’un degré sont ignorés. Exemples valides : `I-V-vi-IV`, `ii-iii`.
- Les degrés sont exclusivement diatoniques à la tonalité et à la gamme choisies. La casse doit correspondre à la triade calculée : majuscule pour majeure ou augmentée, minuscule pour mineure ou diminuée.
- Chaque triade est construite en empilant les degrés 1, 3 et 5 de la gamme. Les symboles de qualité explicites et les accords de septième ne font pas partie de cette syntaxe ; ils restent accessibles par l’API de construction d’accord.
- La progression contient de 1 à 16 degrés. Les degrés inconnus (dont `VIII`), l’entrée vide, une tonalité/racine incohérente, une gamme invalide ou un accord sortant de 0–127 font échouer toute la résolution ; aucune progression partielle n’est renvoyée.

## Tests attendus

`Tests/TheoryTests.cpp` doit vérifier les 12 classes et les deux écritures, les six gammes et leur caractère heptatonique, les intervalles signés et transpositions aux bornes, les huit qualités d’accord et tous les renversements valides, la progression `I-V-vi-IV`, ainsi que les entrées invalides et les hauteurs hors MIDI. Un test de non-régression doit également préserver la sortie seedée existante du générateur.
