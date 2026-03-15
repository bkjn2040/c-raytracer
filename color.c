#pragma once

#include <stdio.h>

#include "vector3.c"

typedef Vector3 Color;

const double COLOR_MULT = 255.999;

void writeColor(FILE* file, const Color* pixel) {
  double r = pixel->x;
  double g = pixel->y;
  double b = pixel->z;

  int rbyte = (int) (COLOR_MULT * r);
  int gbyte = (int) (COLOR_MULT * g);
  int bbyte = (int) (COLOR_MULT * b);

  fprintf(file, "%d %d %d\n", rbyte, gbyte, bbyte);
}
