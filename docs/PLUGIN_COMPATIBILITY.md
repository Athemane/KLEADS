# Compatibilité plugin

Une compilation ou un passage de pluginval ne constitue pas un test de compatibilité DAW. Consigner chaque essai réel, y compris les échecs. `Non testé` signifie qu’aucune conclusion de compatibilité n’est formulée.

La matrice CI active Windows x64, macOS Intel et macOS Apple Silicon. Le job Linux Ubuntu 22.04 est temporairement désactivé ; sa dernière tentative échoue encore au build, sans cause analysée. pluginval 1.0.4 est lancé depuis les binaires officiels et reste `continue-on-error`. Aucun de ces résultats ne change le statut des lignes ci-dessous.

Le glisser-déposer MIDI utilise un fichier temporaire `Kleads_<seed>.mid`. Ce comportement reste à tester dans chaque DAW ; il peut échouer selon l’hôte.

| DAW | Version DAW | OS / version | Format | Version KLEADS | Résultat observé | Date / notes |
|---|---|---|---|---|---|---|
| FL Studio | Non testé | Windows 10/11 x64 | VST3 | — | Non testé | — |
| FL Studio | Non testé | macOS Catalina 10.15+ (Intel x86_64) | VST3 | — | Non testé | — |
| FL Studio | Non testé | macOS Big Sur 11.0+ (Apple Silicon arm64) | VST3 | — | Non testé | — |
| Ableton Live | Non testé | Windows 10/11 x64 | VST3 | — | Drag & Drop MIDI à tester ; peut échouer | — |
| Ableton Live | Non testé | macOS Catalina 10.15+ (Intel x86_64) | VST3 | — | Drag & Drop MIDI à tester ; peut échouer | — |
| Ableton Live | Non testé | macOS Big Sur 11.0+ (Apple Silicon arm64) | VST3 | — | Drag & Drop MIDI à tester ; peut échouer | — |
| Reaper | Non testé | Windows 10/11 x64 | VST3 | — | Non testé | — |
| Reaper | Non testé | macOS Catalina 10.15+ (Intel x86_64) | VST3 | — | Non testé | — |
| Reaper | Non testé | macOS Big Sur 11.0+ (Apple Silicon arm64) | VST3 | — | Non testé | — |
| Logic Pro | Non testé | macOS Catalina 10.15+ Intel / Big Sur 11.0+ Apple Silicon | AU / MIDI FX à étudier | — | Non testé | — |
| Hôte Linux à préciser | Non testé | Ubuntu 22.04 x86_64 | VST3 | — | Non testé | — |

## Procédure de relevé

Pour chaque ligne, indiquer l’OS exact, la version complète de l’hôte, le build/plugin utilisé, le format, le routage, la réception MIDI, les positions/durées, le transport lecture/arrêt, la sauvegarde/reouverture du projet, et les étapes reproductibles. Ne pas transformer une validation VST3 générique en validation de transport MIDI dans un DAW.
