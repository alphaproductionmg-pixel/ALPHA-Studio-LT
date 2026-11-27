#pragma once
// 10 outils d'édition Cubase (voir docs/08-RACCOURCIS.md)
enum class EditTool {
    Select = 1,   // 1 - flèche
    Range = 2,    // 2 - plage
    Split = 3,    // 3 - ciseaux
    Glue = 4,     // 4 - colle
    Erase = 5,    // 5 - gomme
    Zoom = 6,     // 6
    Mute = 7,     // 7
    Draw = 8,     // 8 - crayon
    Play = 9,     // 9 - lecture
    Drumstick = 0 // 0 - batterie
};
// F10 = outil suivant, F9 = outil précédent
