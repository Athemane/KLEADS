# Consignes pour les assistants IA

Ces consignes sont tirées des passages `[INSTRUCTIONS IA — INTERNE AU PROJET]` de `docs/KLEADS_Dossier_Complet_Projet.txt`. Elles complètent les instructions de la personne propriétaire du projet et ne les remplacent pas.

## Produit et portée

- Traiter KLEADS comme un générateur MIDI créatif, sans banque de sons. Ne pas le transformer en synthétiseur, sampler, séquenceur audio ou outil de mixage.
- Garder séparés la génération MIDI, la préécoute sonore, le transport vers le DAW et l’export.
- Ne pas présenter une compatibilité DAW ni un comportement MIDI comme garanti sans test réel dans l’hôte concerné.
- Ne pas déplacer l’export MIDI de base ou le drag-and-drop de base derrière un paywall sans autorisation explicite. Ne pas inventer prix, paliers ou conditions commerciales.
- Traiter les points ouverts du dossier comme non décidés. Pour une décision structurante, présenter options, conséquences et incertitudes ; la personne propriétaire décide.

## Structure actuelle du dépôt

- `Source/Core/Model` contient le modèle MIDI (`Note`) en PPQ 960 ; `Generation` contient `MidiGenerator` ; `Export` contient les données d’export sans JUCE ; `Realtime` contient `TimedNoteOff` et `TransportScheduler`. Le cœur reste indépendant de JUCE.
- `Source/Plugin` contient `PluginProcessor`, `PluginEditor` et l’adaptateur JUCE `JuceMidiFileWriter`.
- `Source/Shared/Localization` contient les clés et valeurs d’interface FR/EN.
- `Tests/CoreTests.cpp` couvre le cœur et les chaînes ; `Tests/JuceMidiExportTests.cpp` vérifie l’écriture et la relecture MIDI avec JUCE.
- La CI active Windows x64, macOS Intel et macOS Apple Silicon. Le job Linux Ubuntu 22.04 est temporairement retiré de la matrice ; ses étapes conditionnelles sont conservées pour réactivation. Cela ne constitue pas un support Linux validé.
- La validation VST3 utilise les exécutables pluginval 1.0.4 téléchargés depuis la release. Les étapes pluginval sont `continue-on-error` et ne prouvent pas la compatibilité avec un DAW.

## Développement

- Respecter C++17 tant que la décision n’est pas changée. Ne pas inventer d’API JUCE ; vérifier la version épinglée et sa documentation.
- Cibles actuelles : Windows 10/11 x64, macOS Catalina 10.15+ Intel et macOS Big Sur 11.0+ Apple Silicon. Linux x86_64, avec Ubuntu 22.04 comme base prévue, est temporairement désactivé dans la matrice CI après un échec au build dont la cause exacte n’est pas analysée. Les deux architectures macOS sont compilées séparément ; aucune compatibilité universelle Linux ne doit être promise sans essais par distribution.
- Ne pas concentrer la logique dans `PluginProcessor.cpp`. Le processor coordonne les modules.
- Le cœur de génération et le modèle MIDI restent indépendants de JUCE et testables sans hôte.
- Ne pas faire d’accès disque, réseau, chargement lourd ou allocation imprévisible dans le thread audio. Utiliser une communication adaptée entre UI et audio.
- Avant toute dépendance supplémentaire, expliquer rôle, licence, coût éventuel, maintenance et portabilité ; vérifier si JUCE ou la bibliothèque standard suffit.
- Spécifier une fonctionnalité avant de l’implémenter : comportement, validation, cas limites et tests. Ne pas déclarer une UI fonctionnelle si sa logique ou ses tests manquent.
- Respecter l’identité rétro industrielle inspirée de Windows 95 ; préserver lisibilité et accessibilité. Toute animation reste hors du traitement audio.
- Utiliser des clés de chaînes traduisibles ; prévoir français et anglais. Adapter les textes longs aux deux langues.

## Vérification et collaboration

- Répondre en français sauf demande contraire. Donner des étapes ordonnées, le terminal et le dossier concernés, des commandes adaptées à l’OS, et des résultats attendus.
- Distinguer faits, hypothèses et propositions ; vérifier les informations sensibles aux versions. Ne jamais inventer chemins, sorties ou résultats de compilation.
- Avant les changements importants, relever les fichiers concernés. Ne pas écraser des modifications utilisateur et ne pas supprimer du code non compris.
- Après modification, vérifier includes, noms, CMake, chemins et types. Indiquer les commandes réellement exécutées et tests non exécutés.
- Pour les tests DAW, consigner version du DAW, OS, plugin, format, étapes, résultat observé et logs utiles. Un échec ne doit pas être masqué par une affirmation générique.
- Ne pas inclure de secrets ; ne pas demander de publier le dépôt privé ; respecter les droits d’auteur et vérifier les licences.
- Ne pas donner d’avis juridique définitif. Vérifier la licence JUCE applicable avant toute distribution et conserver les notices.
- Garder la documentation à jour ; ne jamais présenter une hypothèse comme une décision validée.
