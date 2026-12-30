# Journal des décisions techniques

Ce journal distingue les décisions prises des sujets encore ouverts. Ajouter une entrée datée pour toute décision d’architecture importante.

## 2026-12-30 — C++17 et séparation du cœur

- **Décision :** conserver C++17 ; compiler `kleads_core` en bibliothèque statique sans inclure JUCE dans ses en-têtes ou ses sources.
- **Raison :** rendre le modèle MIDI et les tests portables et indépendants de l’hôte plugin.
- **Conséquence :** l’adaptateur JUCE convertit entre les types du plugin et les types du cœur.
- **Révision :** possible si un besoin concret de langage ou de bibliothèque est établi.

## 2026-12-30 — Résolution temporelle du modèle

- **Décision :** le modèle interne exprime position et durée en ticks entiers, à raison de 960 ticks par noire.
- **Raison :** résolution explicitement retenue dans le cadrage du projet.
- **Conséquence :** les conversions depuis/vers le temps de l’hôte et le format MIDI sont des responsabilités d’adaptateur/export, documentées et testées séparément.

## 2026-12-30 — Version JUCE

- **Décision :** épingler JUCE sur le tag stable `9.0.7` dans `external/JUCE`.
- **Raison :** version stable publiée le 7 décembre 2026, incluant des correctifs de sécurité et de portabilité ; source : [releases officielles JUCE](https://github.com/juce-framework/JUCE/releases).
- **Conséquence :** le commit exact du sous-module sera enregistré par Git ; mettre à jour JUCE nécessitera une décision et une validation CI dédiées.
- **Licence :** le régime applicable à la distribution de KLEADS reste à vérifier avant toute distribution. Ce choix technique ne tranche pas la licence produit.

## 2026-12-30 — Cibles de systèmes et architectures

- **Décision :** cibler Windows 10/11 x64, macOS Catalina 10.15 minimum sur Intel x86_64, et macOS Big Sur 11.0 minimum sur Apple Silicon arm64. Construire et valider séparément les deux architectures macOS.
- **Raison :** précision apportée par le propriétaire du projet.
- **Raison technique :** Catalina ne peut pas fonctionner sur les Mac Apple Silicon ; le déploiement arm64 commence à macOS 11.0.
- **Limite :** la compilation CI de l’architecture Intel ne remplace pas encore un test dans un DAW sur un Mac Intel réel.

## 2026-12-30 — Cible Linux

- **Décision :** ajouter Linux x86_64, avec Ubuntu 22.04 LTS comme base de build et de CI.
- **Raison :** demande du propriétaire ; cible choisie parmi x86_64 pour distributions courantes, x86_64 + ARM64, ou AppImage.
- **Conséquence :** la CI construit VST3 et Standalone sur Ubuntu 22.04. Un binaire Linux unique ne garantit pas chaque distribution ni chaque jeu de bibliothèques ; les cibles réelles doivent être consignées après tests.

## Sujets ouverts

- Licence JUCE applicable au modèle de distribution envisagé.
- Cibles minimales Windows/macOS et architectures de distribution.
- Type VST3 exact et comportement de sortie MIDI dans chaque hôte.
- Stratégie AU, en particulier le cas Logic Pro / MIDI FX.
- Politique de seeds et garanties de déterminisme du générateur.
- Politique de traduction et langue initiale sélectionnée.
