#pragma once

#include <math.h>

typedef struct {
  double x, y ,z;
} Vector3;

Vector3 add(const Vector3 a, const Vector3 b) {
  return (Vector3) {
    a.x + b.x,
    a.y + b.y,
    a.z + b.z
  };
}

Vector3 neg(const Vector3 v) {
  return (Vector3) {
    -v.x,
    -v.y,
    -v.z
  };
}

Vector3 sub(const Vector3 a, const Vector3 b) {
  return (Vector3) {
    a.x - b.x,
    a.y - b.y,
    a.z - b.z
  };
}

double dot(const Vector3 a, const Vector3 b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

double lengthSq(const Vector3 v) {
  return dot(v, v);
}

double length(const Vector3 v) {
  return sqrt(lengthSq(v));
}

Vector3 scale(const Vector3 v, const double factor) {
  return (Vector3) {
    factor * v.x,
    factor * v.y,
    factor * v.z
  };
}

Vector3 cross(const Vector3 a, const Vector3 b) {
  return (Vector3) {
    a.y * b.z - a.z * b.y,
    a.z * b.x - a.x * b.z,
    a.x * b.y - a.y * b.x
  };
}

Vector3 dir(const Vector3 v) {
  return scale(v, 1 / length(v));
}

