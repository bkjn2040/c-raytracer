#include <stdio.h>
#include <unistd.h>

#include "vector3.c"
#include "ray.c"
#include "color.c"

FILE* open_file(char* filename) {
  return fopen(filename, "w");
}

Color ray_color(const Ray* ray) {
  return (Color) { 0.0, 0.0, 0.0 };
}

int main() {
  // Calculate Image Data
  double aspect_ratio = 16.0 / 9.0;
  int image_width = 400;
  int image_height = image_width / aspect_ratio;
  image_height = image_height < 1 ? 1 : image_height;

  // Camera Variables
  double focal_length = 1.0;
  double viewport_height = 2.0;
  double viewport_width = viewport_height * ((double) image_width / image_height);
  Vector3 camera_origin = { 0.0, 0.0, 0.0 };

  // Calculate viewport corner in world coordinate
  Vector3 viewport_u = { viewport_width, 0.0, 0.0 };
  Vector3 viewport_v = { 0.0, -viewport_height, 0.0 };

  Vector3 viewport_top_left = sub(sub(sub(camera_origin, (Vector3) { 0.0, 0.0, focal_length }), scale(viewport_u, 0.5)), scale(viewport_v, 0.5));
  
  // Map image space to world space
  Vector3 pixel_delta_u = scale(viewport_u, 1 / image_width);
  Vector3 pixel_delta_v = scale(viewport_v, 1 / image_height);
  Vector3 pixel_origin_pos = add(viewport_top_left, scale(add(pixel_delta_u, pixel_delta_v), 0.5));

  // Open Image
  FILE* file = open_file("./out/image.ppm");

  // Write Image
  fprintf(file, "P3\n%d %d\n255\n", image_width, image_height);

  for (size_t i = 0; i < image_height; ++i) {
    fprintf(stdout, "\rScanlines remaining: %3d", image_height - i);
    fflush(stdout);

    for (size_t j = 0; j < image_width; ++j ) {
      Vector3 cur_pixel = add(pixel_origin_pos, add(scale(pixel_delta_u, i), scale(pixel_delta_v, j)));
      Vector3 ray_dir = sub(cur_pixel, camera_origin); // Not normalized for performance
      Ray ray = { camera_origin, ray_dir };

      Color color = ray_color(&ray);
      writeColor(file, &color);
    }
  }

  fprintf(stdout, "\nDone");

  fclose(file);
}
