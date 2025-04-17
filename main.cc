#include "vec3.h"
#include "hittable_list.h"
#include "sphere.h"
#include "camera.h"
#include <memory>
#include "material.h"

int main() {

    // World
    hittable_list world;
    auto material_ground = make_shared<lambertian>(color(0.8, 0.8, 0.0));
    auto material_center = make_shared<lambertian>(color(0.1, 0.2, 0.5));
    auto material_left   = make_shared<dielectric>(1.50);
    auto material_bubble = make_shared<dielectric>(1.00 / 1.50);
    auto material_right  = make_shared<metal>(color(0.8, 0.6, 0.2), 1.0);

    world.add(make_shared<sphere>(point3( 0.0, -100.5, -1.0), 100.0, material_ground));
    world.add(make_shared<sphere>(point3( 0.0,    0.0, -1.2),   0.5, material_center));
    world.add(make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.5, material_left));
    world.add(make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.4, material_bubble));
    world.add(make_shared<sphere>(point3( 1.0,    0.0, -1.0),   0.5, material_right));
    
    // Camera
    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;
    cam.vfov              = 20;
    cam.lookfrom          = point3(-2,2,1);
    cam.lookat            = point3(0,0,-1);
    cam.vup               = vec3(0,1,0);
    cam.defocus_angle = 10.0;
    cam.focus_dist    = 3.4;

    cam.render(world);
    
    return 0;
}





/* 
    Proof of viewport aspect ration = image aspect ratio
    N_x = image width  in pixels, N_y = image height in pixels, W = viewport width and H = viewport height.
    Horizontal per pixel spacing in viewport: s_x = W/N_x
    vertical per pixel spacing in viewport: s_y = H/N_y
    Square pixel arrangement in image => s_x = s_y
    W/N_x = H/N_y => W/H = N_x/N_y
    Therefore, the viewport aspect ration W/H must be equal to the image aspect ratio N_x/N_y.
*/