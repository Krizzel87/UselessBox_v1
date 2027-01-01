#pragma once
// Wenn Dateien fehlen oder fehlerhaft sind, laeuft die Box trotzdem.
constexpr const char* STANDARD_SCHALTER =
    R"({"schritte":[{"deckel":100,"ms":400},{"druecken":350},{"deckel":0,"ms":400}]})";
constexpr const char* STANDARD_LUGEN =
    R"({"schritte":[{"deckel":30,"ms":600},{"warten":500},{"deckel":0,"ms":300}]})";
