#include "Strings.h"

namespace kleads::localization {

std::string_view text(StringId id, Language language) noexcept {
    const bool french = language == Language::french;
    switch (id) {
        case StringId::appName: return "KLEADS";
        case StringId::generate: return french ? "Générer" : "Generate";
        case StringId::variation: return french ? "Variation" : "Variation";
        case StringId::testC4: return french ? "Tester C4" : "Test C4";
        case StringId::saveMidi: return french ? "Enregistrer .mid" : "Save .mid";
        case StringId::dragMidiToDaw: return french ? "Glisser .mid vers le DAW" : "Drag .mid to DAW";
        case StringId::tonic: return french ? "Tonique" : "Root";
        case StringId::scale: return french ? "Gamme" : "Scale";
        case StringId::measures: return french ? "Mesures" : "Bars";
        case StringId::density: return french ? "Densité" : "Density";
        case StringId::seed: return french ? "Seed" : "Seed";
        case StringId::lockSeed: return french ? "Verrouiller la seed" : "Lock seed";
        case StringId::tonicC: return french ? "Do" : "C";
        case StringId::tonicCSharp: return french ? "Do♯" : "C♯";
        case StringId::tonicD: return french ? "Ré" : "D";
        case StringId::tonicDSharp: return french ? "Ré♯" : "D♯";
        case StringId::tonicE: return french ? "Mi" : "E";
        case StringId::tonicF: return french ? "Fa" : "F";
        case StringId::tonicFSharp: return french ? "Fa♯" : "F♯";
        case StringId::tonicG: return french ? "Sol" : "G";
        case StringId::tonicGSharp: return french ? "Sol♯" : "G♯";
        case StringId::tonicA: return french ? "La" : "A";
        case StringId::tonicASharp: return french ? "La♯" : "A♯";
        case StringId::tonicB: return french ? "Si" : "B";
        case StringId::scaleMinor: return french ? "Mineure" : "Minor";
        case StringId::scalePhrygian: return french ? "Phrygienne" : "Phrygian";
        case StringId::scaleHarmonicMinor:
            return french ? "Mineure harmonique" : "Harmonic minor";
        case StringId::scalePhrygianDominant:
            return french ? "Phrygienne dominante" : "Phrygian dominant";
        case StringId::scaleDorian: return french ? "Dorienne" : "Dorian";
        case StringId::scaleMajor: return french ? "Majeure" : "Major";
    }
    return {};
}

} // namespace kleads::localization
