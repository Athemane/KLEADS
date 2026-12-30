# KLEADS

KLEADS est un plugin de génération MIDI pour les producteurs de musique électronique. Il génère des données MIDI ; il ne contient ni banque de sons ni sampler. La préécoute sonore, le transport MIDI vers l’hôte et l’export de fichiers MIDI sont des responsabilités distinctes.

## État du projet

Le dépôt est au stade de fondation technique. Le tag JUCE retenu est `9.0.7`, mais le sous-module n’a pas pu être cloné dans cette session faute de résolution réseau vers GitHub. La licence à appliquer avant distribution reste à vérifier. Aucune compatibilité DAW n’est déclarée tant qu’elle n’a pas été testée dans l’hôte concerné.

## Cibles

- Windows 10/11 x64 ; macOS Catalina 10.15 minimum sur Intel et macOS Big Sur 11.0 minimum sur Apple Silicon ; Linux x86_64 avec Ubuntu 22.04 comme base CI
- C++17 et CMake
- VST3 et Standalone d’abord ; AU sera étudié séparément
- JUCE en sous-module Git dans `external/JUCE`, tag retenu `9.0.7`
- Cœur de données MIDI et de génération indépendant de JUCE

## Arborescence

```text
Source/
  Core/                 # C++ standard uniquement
    Generation/         # moteur de génération
    Model/              # modèle de notes, positions en ticks PPQ
    Export/             # conversion / export MIDI, sans UI
  Plugin/               # adaptateurs JUCE : processor et editor
  Shared/               # chaînes FR/EN et utilitaires partagés sans logique musicale
Tests/                  # tests unitaires du cœur et tests d’intégration ciblés
docs/                   # décisions, feuille de route, compatibilité DAW
external/JUCE/          # sous-module JUCE, une fois le tag validé
```

Le modèle temporel cible est de 960 ticks par noire. Les positions et durées sont des entiers en ticks ; le cœur ne dépend pas de JUCE. Génération MIDI, préécoute, transport vers le DAW et export restent séparés.

## Configuration et compilation

Prérequis : Git avec prise en charge des sous-modules, CMake, un compilateur C++17, Visual Studio 2022 avec les composants C++ desktop sous Windows ou Xcode sous macOS. Depuis la racine du dépôt, ajouter une seule fois le sous-module épinglé, puis l’initialiser sur tout clone :

```sh
git submodule add --depth 1 --branch 9.0.7 https://github.com/juce-framework/JUCE.git external/JUCE
git submodule update --init --recursive
```

Configuration et compilation :

**Windows 11 — PowerShell**

```powershell
cmake -S . -B build -A x64 -DCMAKE_BUILD_TYPE=Release -DKLEADS_BUILD_PLUGIN=ON -DKLEADS_BUILD_TESTS=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

**macOS Intel — zsh**

```zsh
cmake -S . -B build-intel -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=x86_64 -DCMAKE_OSX_DEPLOYMENT_TARGET=10.15 -DKLEADS_BUILD_PLUGIN=ON -DKLEADS_BUILD_TESTS=ON
cmake --build build-intel --config Release --parallel
ctest --test-dir build-intel -C Release --output-on-failure
```

**macOS Apple Silicon — zsh**

```zsh
cmake -S . -B build-arm64 -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 -DKLEADS_BUILD_PLUGIN=ON -DKLEADS_BUILD_TESTS=ON
cmake --build build-arm64 --config Release --parallel
ctest --test-dir build-arm64 -C Release --output-on-failure
```

**Linux x86_64 — Ubuntu 22.04 ou dérivée**

Installer les dépendances JUCE :

```sh
sudo apt-get update
sudo apt-get install --yes libasound2-dev libjack-jackd2-dev libfreetype-dev libfontconfig1-dev libx11-dev libxcomposite-dev libxcursor-dev libxext-dev libxinerama-dev libxrandr-dev libxrender-dev libxi-dev libegl-dev libglu1-mesa-dev mesa-common-dev
```

Puis configurer et compiler :

```sh
cmake -S . -B build-linux -DCMAKE_BUILD_TYPE=Release -DKLEADS_BUILD_PLUGIN=ON -DKLEADS_BUILD_TESTS=ON
cmake --build build-linux --config Release --parallel
ctest --test-dir build-linux -C Release --output-on-failure
```

Ubuntu 22.04 est la base de compilation et de validation CI ; la compatibilité avec chaque distribution Linux doit être testée séparément.

## Tests

CTest est prévu pour les tests du cœur indépendant de JUCE. Les tests de compatibilité MIDI doivent être consignés par DAW, version, OS, format et résultat dans `docs/PLUGIN_COMPATIBILITY.md`. Une compilation seule ne prouve pas le transport MIDI dans un hôte.

## Internationalisation

Les chaînes d’interface doivent être adressées par des clés et avoir une valeur française et anglaise dès leur création. La traduction complète de l’interface n’est pas encore entreprise.

## Licence et distribution

La licence JUCE applicable et les licences des dépendances doivent être vérifiées avant toute distribution. Ce dépôt ne fixe pas de licence produit.
