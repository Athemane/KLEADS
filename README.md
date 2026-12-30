# KLEADS

KLEADS est un plugin générateur MIDI pour les producteurs de musique électronique. Il génère et exporte des données MIDI ; il ne contient ni synthétiseur, ni sampler, ni banque de sons.

## Prototype 002

- `MidiGenerator` génère un pattern déterministe avec une seed `uint32_t`, six gammes et une grille de doubles-croches en 4/4.
- Le modèle de note utilise 960 ticks par noire. `MidiExport` décrit les données d’export sans JUCE ; `JuceMidiFileWriter` écrit le fichier MIDI avec tempo et signature 4/4.
- `TimedNoteOff` gère la note de test C4 de 250 ms entre blocs audio. `TransportScheduler` ordonnance les notes selon BPM, PPQ et état de lecture de l’hôte.
- L’éditeur contient les contrôles de génération, Test C4, Save `.mid` et glisser-déposer. Les chaînes de l’interface minimale existent en français et anglais.
- Les tests sont `Tests/CoreTests.cpp` et `Tests/JuceMidiExportTests.cpp`.

Le générateur, l’export fichier, le transport MIDI vers l’hôte et toute préécoute sonore sont des responsabilités distinctes. Aucune préécoute sonore n’est implémentée.

## Cibles et état de la CI

- Windows 10/11 x64 avec VST3 et Standalone.
- macOS Catalina 10.15 minimum sur Intel x86_64 et macOS Big Sur 11.0 minimum sur Apple Silicon arm64, compilés séparément.
- Linux x86_64 avec Ubuntu 22.04 est une cible envisagée, mais son job CI est temporairement désactivé. `libcurl4-openssl-dev` a été ajouté aux dépendances ; le build échoue encore à l’étape **Build plugin and tests**. La cause exacte n’a pas été analysée. Les étapes Linux apt, Xvfb et pluginval sont conservées dans le workflow pour une réactivation ultérieure.
- Le workflow utilise les binaires pluginval 1.0.4. Ses étapes sont actuellement `continue-on-error` ; leur présence ne certifie pas la compatibilité avec un DAW.

Aucune compatibilité DAW n’est déclarée sans essai réel. Voir [la matrice de compatibilité](docs/PLUGIN_COMPATIBILITY.md).

## Prérequis

- Git avec support des sous-modules.
- CMake 3.22 ou plus récent.
- Compilateur C++17 et outils de build de la plateforme.
- Windows : Visual Studio 2022 avec la charge de travail **Desktop development with C++**.
- macOS : Xcode et ses outils en ligne de commande.
- JUCE est épinglé au tag `9.0.7` dans `external/JUCE`.

À la racine du dépôt, initialiser le sous-module sur un clone neuf :

```sh
git submodule update --init --recursive
```

## Compilation et tests

### Windows 10/11 — PowerShell

```powershell
cmake -S . -B build-win -A x64 -DCMAKE_BUILD_TYPE=Release -DKLEADS_BUILD_PLUGIN=ON -DKLEADS_BUILD_TESTS=ON
cmake --build build-win --config Release --parallel
ctest --test-dir build-win -C Release --output-on-failure
```

### macOS Intel — zsh

```zsh
cmake -S . -B build-macos-intel -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=x86_64 -DCMAKE_OSX_DEPLOYMENT_TARGET=10.15 -DKLEADS_BUILD_PLUGIN=ON -DKLEADS_BUILD_TESTS=ON
cmake --build build-macos-intel --config Release --parallel
ctest --test-dir build-macos-intel -C Release --output-on-failure
```

### macOS Apple Silicon — zsh

```zsh
cmake -S . -B build-macos-arm64 -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 -DKLEADS_BUILD_PLUGIN=ON -DKLEADS_BUILD_TESTS=ON
cmake --build build-macos-arm64 --config Release --parallel
ctest --test-dir build-macos-arm64 -C Release --output-on-failure
```

Avec les deux options de build activées, CTest enregistre `kleads.core` et `kleads.juce_midi_export`. La compilation et CTest ne remplacent pas un test dans un DAW.

## Installation du VST3 local

Avec une configuration Release, JUCE produit normalement le bundle sous `KLEADS_artefacts/Release/VST3/KLEADS.vst3` dans le dossier de build.

**Windows — PowerShell** (copie système, ouvrir PowerShell avec les droits nécessaires) :

```powershell
$Vst3Directory = Join-Path $env:CommonProgramFiles 'VST3'
New-Item -ItemType Directory -Force $Vst3Directory | Out-Null
Copy-Item -LiteralPath 'build-win\KLEADS_artefacts\Release\VST3\KLEADS.vst3' -Destination $Vst3Directory -Recurse -Force
```

**macOS — zsh** (exemple Apple Silicon ; remplacer le dossier de build pour Intel) :

```zsh
mkdir -p "$HOME/Library/Audio/Plug-Ins/VST3"
ditto build-macos-arm64/KLEADS_artefacts/Release/VST3/KLEADS.vst3 "$HOME/Library/Audio/Plug-Ins/VST3/KLEADS.vst3"
```

Redémarrer ou rescanner les plugins dans le DAW après installation.

## Documentation

- [Feuille de route](docs/ROADMAP.md)
- [Décisions techniques](docs/DECISIONS.md)
- [Compatibilité plugin / DAW](docs/PLUGIN_COMPATIBILITY.md)
- [Consignes pour assistants](AGENTS.md)

## Licence

La licence produit n’est pas fixée ici. Le choix de licence JUCE (AGPLv3 ou commerciale) doit être tranché et vérifié avant toute distribution.
