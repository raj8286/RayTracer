#include "vec3.h"
#include "hittable_list.h"
#include "sphere.h"
#include "camera.h"
#include <memory>


int main() {

    // World
    hittable_list world;
    world.add(std::make_shared<sphere>(point3(0, 0, -1), 0.5));
    world.add(std::make_shared<sphere>(point3(0,-100.5,-1), 100));
    
    // Camera
    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;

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