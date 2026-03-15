#pragma once

#include "vector3.c"

typedef struct {
  Vector3 origin;
  Vector3 direction;
} Ray;

Vector3 positionAt(const Ray* ray, const double t) {
  Vector3 scaled = scale(ray->direction, t);
  return add(ray->origin, scaled);
}

