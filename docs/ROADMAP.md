# Feuille de route

Les sprints sont des étapes techniques, sans calendrier promis. Chaque Definition of Done (DoD) est vérifiable. Aucun sprint ne déclare une compatibilité hôte sans essai réel dans l’hôte et consignation du résultat.

## Sprint 01 — Fondations de build

- Mettre en place CMake, JUCE épinglé, cibles core/plugin/Standalone et CI Windows/macOS.
- **DoD :** les deux runners configurent et compilent les cibles prévues ; CTest est exécuté ; pluginval termine avec code de succès sur le VST3 ; version JUCE et résultats sont visibles dans le dépôt/CI.

## Sprint 02 — Validation du transport MIDI

- Vérifier séparément FL Studio, Ableton Live et Reaper.
- **DoD :** une ligne par combinaison testée dans la matrice, avec versions, OS, format, étapes, résultat observé et date ; aucune cellule non testée n’est marquée compatible.

## Sprint 03 — Modèle de notes

- Définir les invariants de Note, les ticks PPQ, vélocités et canaux.
- **DoD :** tests unitaires couvrent valeurs limites valides/invalides, durées et bornes MIDI ; 100 % passent sous CTest sur Windows et macOS.

## Sprint 04 — Théorie musicale

- Spécifier puis implémenter les types musicaux prévus dans le dossier produit.
- **DoD :** chaque type public a une spécification, des tests de cas normaux et limites, et aucune dépendance JUCE.

## Sprint 05 — Premier générateur

- Ajouter la génération mélodique après validation des entrées/sorties du moteur.
- **DoD :** résultats reproductibles avec seed fixée, invariants MIDI vérifiés par tests, et tests statistiques bornés sans assertion musicale subjective.

## Sprint 06 — Interface de génération

- Intégrer les contrôles spécifiés et présenter les données générées.
- **DoD :** chaque contrôle a un état initial, une entrée valide/invalide et une interaction vérifiée ; aucune logique de génération n’est dupliquée dans l’éditeur.

## Sprint 07 — Piano roll miniature

- Concevoir l’édition des notes conformément à une spécification dédiée.
- **DoD :** tests couvrent création, suppression, déplacement, redimensionnement et hauteur ; les données résultantes respectent les invariants du modèle.

## Sprint 08 — Export MIDI

- Implémenter l’export de fichier et évaluer le drag-and-drop par hôte.
- **DoD :** fichiers exportés sont relus par un test automatisé avec positions, durées, vélocités et canaux préservés ; chaque hôte déclaré est testé réellement et consigné.

## Sprint 09 — Préécoute

- Étudier et intégrer le moteur sonore de préécoute sans couplage aux données exportées.
- **DoD :** le chemin audio est testé sur fréquences/états définis, aucune opération fichier n’a lieu dans `processBlock`, et une mesure documentée respecte le budget CPU fixé avant implémentation.

## Sprint 10 — Générateurs avancés

- Ajouter contre-mélodies, arpèges, accords et génération guidée selon des spécifications distinctes.
- **DoD :** chaque générateur possède des tests dédiés et une seed testable ; les sorties respectent les invariants du modèle.

## Sprint 11 — Presets et internationalisation

- Ajouter presets et compléter progressivement les chaînes FR/EN.
- **DoD :** aller-retour sauvegarde/chargement vérifié pour un preset ; chaque chaîne affichée possède les deux entrées FR et EN ou un fallback documenté ; aucun texte UI n’est codé en dur dans un composant.

## Sprint 12 — Préparation à la distribution

- Vérifier dépendances/licences, builds et exigences de signature/notarisation.
- **DoD :** inventaire de licences daté, builds reproductibles pour les plateformes retenues, validation de chaque paquet et documentation des prérequis de signature ; aucun statut de distribution n’est revendiqué sans ces preuves.
