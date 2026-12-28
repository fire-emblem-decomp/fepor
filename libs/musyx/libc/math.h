#ifndef _MATH_H_
#define _MATH_H_
// minimal libc math for musyx: declarations plus the msl inline sqrtf

#define M_PI 3.14159265358979323846f

double fabs(double x);
double sin(double x);
double cos(double x);
double sqrt(double x);
double floor(double x);
double fmod(double x, double y);
double log(double x);
double pow(double x, double y);
float sinf(float x);
float cosf(float x);
float tanf(float x);
float acosf(float x);

// fe9: its msl has floorf/powf/fmodf as inline wrappers around the double functions
extern inline float floorf(float x) { return floor(x); }
extern inline float powf(float x, float y) { return pow(x, y); }
extern inline float fmodf(float x, float y) { return fmod(x, y); }

extern inline float sqrtf(float x) {
  static const double _half = .5;
  static const double _three = 3.0;
  volatile float y;
  if (x > 0.0f) {
    double guess = __frsqrte((double)x);
    guess = _half * guess * (_three - guess * guess * x);
    guess = _half * guess * (_three - guess * guess * x);
    guess = _half * guess * (_three - guess * guess * x);
    y = (float)(x * guess);
    return y;
  }
  return x;
}

#define fabs(x) __fabs(x)
#define fabsf(x) __fabsf(x)

#endif
