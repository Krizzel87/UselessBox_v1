#pragma once
// Touch mit zwei Schwellen (Hysterese): "an" liegt hoeher als "aus".
// So flattert der Wert an der Grenze nicht zwischen beruehrt und frei.

inline bool touchZustand(bool war, float roh, float ruhe, int anProzent, int ausProzent) {
  int prozent = war ? ausProzent : anProzent;
  return roh > ruhe * (100 + prozent) / 100.0f;
}
