# Export MIDI

`MidiExport` décrit les données d’export en C++17 sans dépendance JUCE : notes, tempo, signature 4/4 et résolution de 960 PPQ. `JuceMidiFileWriter` est l’adaptateur JUCE qui écrit le fichier `.mid`.

L’éditeur propose une sauvegarde par `FileChooser` asynchrone. Pour le glisser-déposer, il écrit un fichier temporaire `Kleads_<seed>.mid` puis le transmet à l’application cible. Le transport MIDI temps réel reste séparé de l’export fichier.

`Tests/JuceMidiExportTests.cpp` relit un fichier exporté et vérifie l’en-tête PPQ, le tempo, la signature 4/4 et les événements note-on/note-off. Le glisser-déposer n’a pas encore été testé dans un DAW ; son fonctionnement dépend de l’hôte.
