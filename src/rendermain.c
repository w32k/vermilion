#include <window.h>
#include <renderer.h>
#include <math.h>
#include <cglm/cglm.h>
#include <FastNoiseLite.h>
#include <math.h>

#define SENS 0.1f


void controls(camera_t* camera){
    vec3 r = {0.0f};
    float speed = 2.5f * win_return_dt();
    if(win_is_key_down(KEY_W)){
        glm_vec3_scale(camera->target, speed, r);
        glm_vec3_add(camera->position, r, camera->position);
    }
    if(win_is_key_down(KEY_S)){
        glm_vec3_scale(camera->target, speed, r);
        glm_vec3_sub(camera->position, r, camera->position);
    }
    if(win_is_key_down(KEY_A)){
        glm_vec3_cross(camera->target, camera->up, r);
        glm_vec3_normalize(r);
        glm_vec3_scale(r, speed, r);
        glm_vec3_sub(camera->position, r, camera->position);
    }
    if(win_is_key_down(KEY_D)){
        glm_vec3_cross(camera->target, camera->up, r);
        glm_vec3_normalize(r);
        glm_vec3_scale(r, speed, r);
        glm_vec3_add(camera->position, r, camera->position);
    }
    if(win_did_mouse_move()){
        float xPos = 0;
        float yPos = 0;
        win_return_rel_mouse_state(&xPos, &yPos);
        yPos *= -1;
        camera->yaw += xPos * SENS;
        camera->pitch += yPos * SENS;
        vec3 direction = {0};
        direction[0] = cosf(RADIAN(camera->yaw)) * cosf(RADIAN(camera->pitch));
        direction[1] = sinf(RADIAN(camera->pitch));
        direction[2] = sinf(RADIAN(camera->yaw)) * cosf(RADIAN(camera->pitch));
        glm_vec3_normalize(direction);
        glm_vec3_copy(direction, camera->target);
    }
}

int main(){
    bool result = win_create("Sift", 800, 600);
    if(result == false){
        return -1;
    }
    camera_t camera = {
        {0.0f, 0.0f, 3.0f},
        {0.0f, 0.0f, -1.0f},
        {0.0f, 1.0f, 0.0f},
        90.0f, 0.0f, 0.0f
    };
    result = res_load_all_atlas_textures();
    if(result == false){
        DEBUG_FAIL("at least one atlas texture fail to load, check message above\n");
    }
    atlasloc_t grassTextures[] = {
        {48, 0, 16, 16}, {48, 0, 16, 16}, {48, 0, 16, 16},
        {48, 0, 16, 16}, {32, 0, 16, 16}, {0, 0, 16, 16}
    };
    atlasloc_t stoneTextures[] = {
        {0, 16, 16, 16}, {x: 48, y:96, width: 16, height: 16}, {0, 16, 16, 16},
        {0, 16, 16, 16}, {0, 16, 16, 16}, {0, 16, 16, 16}
    };

    win_lock_mouse();
    while(!win_should_close()){

        rndr_clear(180, 225, 255, 255);
        rndr_begin();
        controls(&camera);
        if(win_is_key_down(KEY_ESC)){
            return false;
        }
        rndr_begin_3d(&camera);



        rndr_draw_cube((vec3_t){0, 0, 0}, (vec3_t){0.5f, 0.5f, 0.5f}, (vec3_t){1.0f, 1.0f, 1.0f}, 0, ATLAS_TERRAIN, grassTextures);
        rndr_draw_cube((vec3_t){1, 0, 0}, (vec3_t){0.5f, 0.5f, 0.5f}, (vec3_t){1.0f, 1.0f, 1.0f}, 0, ATLAS_TERRAIN, stoneTextures);
        //rndr_draw_texture((vec3_t){0, 1, 0}, (vec3_t){0.5f, 0.5f, 0.5f}, (vec3_t){1.0f, 1.0f, 1.0f}, 0, ATLAS_TERRAIN, (atlasloc_t){48, 96, 16, 16});

        //rndr_draw_texture((vec3_t){0, 0, 0}, (vec3_t){0.5f, 0.5f, 0.5f}, (vec3_t){1.0f, 1.0f, 1.0f}, 0, ATLAS_TERRAIN, (atlasloc_t){0, 0, 16, 16});


        rndr_end_3d();

        rndr_end();
        win_swap_window();
    }
    res_unload_all_atlas_textures();
    win_close();
    return 0;
}
