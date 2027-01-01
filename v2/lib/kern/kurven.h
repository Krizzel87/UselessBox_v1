#pragma once
// Die 14 Bewegungskurven. Eingang t = Anteil der Zeit (0..1),
// Ausgang = Anteil des Wegs (darf bei Back und Elastic kurz ueberschwingen).

#include <math.h>

namespace kurven {

enum Kurve {
  LINEAR = 0, SINE, QUADRATIC, CUBIC, CUBIC_OUT, QUARTIC, CIRCULAR, BACK, ELASTIC,
  QUADRATIC_IN, CUBIC_IN, BOUNCE_IN, PRECISION, BOUNCE_OUT, ANZAHL
};

inline const char* name(int k) {
  static const char* NAMEN[ANZAHL] = {"linear", "sine", "quadratic", "cubic", "cubic_out",
      "quartic", "circular", "back", "elastic", "quadratic_in", "cubic_in", "bounce_in",
      "precision", "bounce_out"};
  return (k >= 0 && k < ANZAHL) ? NAMEN[k] : "?";
}

inline float huepfen(float t) {
  const float n = 7.5625f, d = 2.75f;
  if (t < 1 / d) return n * t * t;
  if (t < 2 / d) { t -= 1.5f / d; return n * t * t + 0.75f; }
  if (t < 2.5f / d) { t -= 2.25f / d; return n * t * t + 0.9375f; }
  t -= 2.625f / d;
  return n * t * t + 0.984375f;
}

// "InOut": erste Haelfte beschleunigen, zweite spiegelbildlich bremsen.
inline float inOutPotenz(float t, float p) {
  return t < 0.5f ? 0.5f * powf(2 * t, p) : 1 - 0.5f * powf(2 - 2 * t, p);
}

inline float wert(int k, float t) {
  const float PI_F = 3.14159265f;
  if (t <= 0) return 0;
  if (t >= 1) return 1;
  switch (k) {
    case SINE: return 0.5f - 0.5f * cosf(PI_F * t);
    case QUADRATIC: return inOutPotenz(t, 2);
    case CUBIC: return inOutPotenz(t, 3);
    case CUBIC_OUT: return 1 - powf(1 - t, 3);
    case QUARTIC: return inOutPotenz(t, 4);
    case CIRCULAR:
      return t < 0.5f ? 0.5f * (1 - sqrtf(1 - 4 * t * t))
                      : 0.5f * (1 + sqrtf(1 - 4 * (1 - t) * (1 - t)));
    case BACK: {
      const float c = 2.6f;
      float u = t < 0.5f ? 2 * t : 2 - 2 * t;
      float v = 0.5f * (u * u * ((c + 1) * u - c));
      return t < 0.5f ? v : 1 - v;
    }
    case ELASTIC:
      return powf(2, -10 * t) * sinf((t * 10 - 0.75f) * (2 * PI_F / 3)) + 1;
    case QUADRATIC_IN: return t * t;
    case CUBIC_IN: return t * t * t;
    case BOUNCE_IN: return 1 - huepfen(1 - t);
    case PRECISION:  // schnell knapp drueber hinaus, dann langsam genau ins Ziel
      return t < 0.6f ? 1.08f * (t / 0.6f) : 1.08f - 0.08f * ((t - 0.6f) / 0.4f);
    case BOUNCE_OUT: return huepfen(t);
    default: return t;
  }
}
}  // namespace kurven
