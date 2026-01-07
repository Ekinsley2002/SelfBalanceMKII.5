const float initialHomePositions[ 8 ] = { 180, 0, 0, 180, 180, 0, 0, 180 };

// ADDED 5 offset more 25 for x, 35 for y
const float homePositions[8] = {145, 25, 35, 155, 145, 25, 35, 155};


// Stable Gallop Gait 1.0
// FL/BR MOVEMENT
// Raise Upper
const int gallopPhase1[8] = {180, 25, 35, 155, 145, 25, 0, 155};

// Move X forward
const int gallopPhase2[8] = {180, 0, 35, 155, 145, 25, 0, 180};

// Drop Upper
const int gallopPhase3[8] = {145, 0, 35, 155, 145, 25, 35, 180};

// Then go back to home to reset X

// FR/BL MOVEMENT
// Raise Upper
const int gallopPhase4[8] = {145, 25, 0, 155, 180, 25, 35, 155};

// Move X Forward
const int gallopPhase5[8] = {145, 25, 0, 180, 180, 0, 35, 155};

// Drop Upper
const int gallopPhase6[8] = {145, 25, 35, 180, 145, 0, 35, 155};
// End of Stable Gallop Gait 1.0

// NEW alternating Gallop Gait Home -> P1 -> Home -> P2 Cycle
const int AlternatingGallopPhase1[8] = {135, 15, 25, 145, 155, 35, 45, 165};

const int AlternatingGallopPhase2[8] = {155, 35, 45, 165, 135, 15, 25, 145};
