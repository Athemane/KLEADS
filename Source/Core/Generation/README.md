# Moteur de génération

`MidiGenerator` est un module C++17 du cœur, sans dépendance JUCE. Il produit un `Pattern` monophonique sur une grille de doubles-croches en 4/4.

Les paramètres sont la tonique (0–11), une des six gammes prises en charge, 1/2/4/8 mesures, une densité de 0 à 1, une plage de notes MIDI et une seed `uint32_t`. La génération utilise `std::mt19937` et des fonctions de tirage définies par le projet ; elle n’utilise pas les distributions de la bibliothèque standard afin de garder la séquence identique entre bibliothèques standard.

`Tests/CoreTests.cpp` vérifie notamment la reproductibilité à seed égale, les gammes, la plage MIDI, les durées et l’absence de chevauchement.
