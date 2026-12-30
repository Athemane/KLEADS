# Journal des décisions techniques

Ajouter une entrée datée pour toute décision d’architecture importante. Les sujets ouverts ne sont pas des décisions prises.

## 2026-12-30 — C++17 et séparation du cœur

- **Décision :** conserver C++17 et compiler `kleads_core` comme bibliothèque statique sans dépendance JUCE.
- **Raison :** garder modèle, génération, export de données et ordonnanceur testables hors hôte JUCE.
- **Alternative écartée :** mettre directement la logique dans `PluginProcessor` ou migrer le langage sans besoin établi.

## 2026-12-30 — Résolution PPQ 960

- **Décision :** stocker `startTick` et `lengthTicks` en ticks entiers, à raison de 960 ticks par noire.
- **Raison :** cette résolution est celle retenue pour le modèle KLEADS et est utilisée par le générateur et l’export MIDI.
- **Alternative écartée :** 480 ticks par noire ou une position interne en temps flottant.

## 2026-12-30 — Seed reproductible

- **Décision :** utiliser une seed `uint32_t`, `std::mt19937` et des fonctions de tirage borné écrites dans le projet. Ne pas utiliser `std::uniform_int_distribution` ni `std::uniform_real_distribution`.
- **Raison :** pour les mêmes paramètres et seed, le mapping des valeurs générées ne dépend pas de l’implémentation des distributions de la bibliothèque standard.
- **Alternative écartée :** les distributions standard, dont les résultats peuvent différer entre bibliothèques C++.

## 2026-12-30 — Version JUCE

- **Décision :** épingler le sous-module `external/JUCE` au tag stable `9.0.7`.
- **Raison :** rendre les builds reproductibles avec une version choisie et enregistrée comme gitlink dans le dépôt.
- **Alternative écartée :** suivre une branche mobile ou mettre à jour automatiquement la dernière version.
- **Licence :** la licence JUCE applicable à la distribution reste à trancher.

## 2026-12-30 — Cibles de systèmes et architectures

- **Décision :** cibler Windows 10/11 x64, macOS Catalina 10.15 minimum sur Intel x86_64 et macOS Big Sur 11.0 minimum sur Apple Silicon arm64. Construire séparément les deux architectures macOS.
- **Raison :** ce sont les cibles demandées pour le projet ; Catalina ne prend pas en charge les Mac Apple Silicon.
- **Alternative écartée :** un binaire macOS universel dans la CI actuelle, qui utilise deux runners distincts.
- **Limite :** une compilation CI ne remplace pas un test DAW sur chaque machine réelle.

## 2026-12-30 — Export glisser-déposer par fichier temporaire

- **Décision :** créer `Kleads_<seed>.mid` dans le dossier temporaire pour le glisser-déposer externe. La sauvegarde utilisateur passe séparément par `FileChooser`.
- **Raison :** le glisser-déposer externe transmet un chemin de fichier à l’application cible, tandis que le contenu MIDI reste séparé du transport MIDI temps réel.
- **Alternative écartée :** tenter de transmettre les événements MIDI ou un flux mémoire comme s’il s’agissait d’un fichier déposé.
- **Limite :** le glisser-déposer n’a pas été validé dans chaque DAW et peut échouer selon l’hôte.

## 2026-12-30 — Tampon de l’ordonnanceur de transport

- **Décision :** limiter `TransportScheduler` à un tableau fixe de 200 événements par bloc. Si le tampon déborde, il vide les notes actives au lieu d’agrandir la structure.
- **Raison :** borner l’espace d’événements utilisé par le chemin temps réel. Cette limite laisse de la place aux messages Test C4 et all-notes-off dans le tampon VST3 JUCE préalloué de 2048 octets.
- **Alternative écartée :** agrandir dynamiquement un conteneur pendant le traitement d’un bloc.

## 2026-12-30 — Langue initiale de l’interface

- **Décision :** utiliser le français si la langue système commence par `fr` ; utiliser l’anglais dans les autres cas.
- **Raison :** le prototype expose les chaînes minimales en français et anglais sans ajouter un sélecteur de langue à l’interface.
- **Alternative écartée :** coder l’interface uniquement en français ou ajouter un contrôle de langue avant d’avoir besoin de ce réglage.

## 2026-12-30 — Validation VST3 par pluginval 1.0.4

- **Décision :** télécharger les binaires de pluginval 1.0.4 dans les jobs Windows/macOS et utiliser la même version dans le job Linux conservé. Les étapes pluginval restent `continue-on-error`.
- **Raison :** l’action `tracktion/pluginval@v2` n’a pas pu être résolue par GitHub Actions (« unable to find version `v2` »).
- **Alternative écartée :** référencer `Tracktion/pluginval/validate@v2` et laisser GitHub échouer à résoudre l’action.
- **Limite :** pluginval n’établit pas la compatibilité avec un DAW.

## 2026-12-30 — Module Theory et gammes partagées

- **Décision :** ajouter `Source/Core/Theory` comme module C++17 indépendant de JUCE et y conserver une seule table canonique pour les six gammes. `MidiGenerator` consomme cette table en gardant son nom de type `core::Scale` et son ordre de tirage.
- **Raison :** centraliser les intervalles de gammes sans modifier le comportement seedé du générateur. Le test de caractérisation compare sa séquence complète de notes, durées, vélocités et canaux.
- **Alternative écartée :** garder une seconde table de gammes dans `MidiGenerator`, ou changer le moteur aléatoire pendant cette refactorisation.

## 2026-12-30 — Grammaire des progressions romaines

- **Décision :** accepter les degrés `I` à `VII` séparés par des tirets, avec casse correspondant à la qualité diatonique ; résoudre des triades seulement, et limiter la sortie à 16 accords stockés dans un tableau fixe.
- **Raison :** fournir une représentation bornée, testable et sans allocation pour le cœur, avec un échec complet si une entrée est invalide.
- **Alternative écartée :** renvoyer une progression partielle, ou ajouter une syntaxe de qualité/accords de septième non spécifiée.
- **Limite :** les huit qualités d’accord, y compris les septièmes, sont constructibles séparément ; la grammaire des progressions ne les encode pas.

## 2026-12-30 — Suspension temporaire du job Linux

- **Décision :** retirer Linux de la matrice CI sans supprimer les étapes Linux conditionnelles de dépendances, Xvfb et pluginval.
- **Raison :** après ajout de `libcurl4-openssl-dev`, Linux échoue encore à l’étape **Build plugin and tests**. La cause exacte n’a pas été analysée.
- **Alternative écartée :** présenter le job comme validé ou supprimer définitivement ses étapes de réactivation.
- **Réactivation :** remettre Ubuntu 22.04 dans la matrice après analyse du log et nouvelle vérification du build.

## Sujets ouverts

- Choisir entre la licence JUCE AGPLv3 et une licence commerciale applicable avant toute distribution ; conserver les notices nécessaires.
- Tester le transport MIDI et le glisser-déposer dans les DAW listés dans `PLUGIN_COMPATIBILITY.md`.
- Étudier séparément la stratégie AU / MIDI FX, notamment pour Logic Pro.
- Spécifier les prochains modèles musicaux avant d’implémenter accords, arpèges ou contre-mélodies.
