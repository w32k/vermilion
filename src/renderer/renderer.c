#include <renderer.h>
#include <string.h>





// ugly temporary function
// will be removed when we eventually create a chunking system, so this disgusting mess of a function won't exist
void rndr_draw_cube(vec3_t position, vec3_t scale, vec3_t rotation, float rotationAngle, atlas_t atlas, atlasloc_t loc[]){
    (void)loc;
    const atlasinfo_t* info = res_get_atlasdata_for_atlas(atlas);
    if(info->texID == 0){
        DEBUG_FAIL("couldn't get valid texture id for atlas %d\n", atlas);
        return;
    }

    float vertices[] = {
        -1.0f, -1.0f, -1.0f,        (loc[0].x + loc[0].width) / info->width, (loc[0].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f, -1.0f,        (loc[0].x) / info->width,                (loc[0].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f, -1.0f,        (loc[0].x) / info->width,                (loc[0].y + loc[0].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f, -1.0f,        (loc[0].x) / info->width,                (loc[0].y + loc[0].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f, -1.0f,        (loc[0].x + loc[0].width) / info->width, (loc[0].y + loc[0].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,        (loc[0].x + loc[0].width) / info->width, (loc[0].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,

        -1.0f, -1.0f,  1.0f,        (loc[1].x) / info->width,                (loc[1].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  1.0f,        (loc[1].x + loc[1].width) / info->width, (loc[1].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  1.0f,        (loc[1].x + loc[1].width) / info->width, (loc[1].y + loc[1].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  1.0f,        (loc[1].x + loc[1].width) / info->width, (loc[1].y + loc[1].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f,  1.0f,        (loc[1].x) / info->width,                (loc[1].y + loc[1].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  1.0f,        (loc[1].x) / info->width,                (loc[1].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,

        -1.0f,  1.0f,  1.0f,        (loc[2].x + loc[2].width) / info->width, (loc[2].y + loc[2].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f, -1.0f,        (loc[2].x) / info->width,                (loc[2].y + loc[2].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,        (loc[2].x) / info->width,                (loc[2].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,        (loc[2].x) / info->width,                (loc[2].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  1.0f,        (loc[2].x + loc[2].width) / info->width, (loc[2].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f,  1.0f,        (loc[2].x + loc[2].width) / info->width, (loc[2].y + loc[2].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,

         1.0f,  1.0f,  1.0f,        (loc[3].x) / info->width,                (loc[3].y + loc[3].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f, -1.0f,        (loc[3].x + loc[3].width) / info->width, (loc[3].y + loc[3].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f, -1.0f,        (loc[3].x + loc[3].width) / info->width, (loc[3].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f, -1.0f,        (loc[3].x + loc[3].width) / info->width, (loc[3].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  1.0f,        (loc[3].x) / info->width,                (loc[3].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  1.0f,        (loc[3].x) / info->width,                (loc[3].y + loc[3].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,

        -1.0f, -1.0f, -1.0f,        (loc[4].x) / info->width,                (loc[4].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f, -1.0f,        (loc[4].x + loc[4].width) / info->width, (loc[4].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  1.0f,        (loc[4].x + loc[4].width) / info->width, (loc[4].y + loc[4].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  1.0f,        (loc[4].x + loc[4].width) / info->width, (loc[4].y + loc[4].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  1.0f,        (loc[4].x) / info->width,                (loc[4].y + loc[4].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,        (loc[4].x) / info->width,                (loc[4].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,

        -1.0f,  1.0f, -1.0f,        (loc[5].x) / info->width,                (loc[5].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f, -1.0f,        (loc[5].x + loc[5].width) / info->width, (loc[5].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  1.0f,        (loc[5].x + loc[5].width) / info->width, (loc[5].y + loc[5].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  1.0f,        (loc[5].x + loc[5].width) / info->width, (loc[5].y + loc[5].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f,  1.0f,        (loc[5].x) / info->width,                (loc[5].y + loc[5].height) / info->height,         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f, -1.0f,        (loc[5].x) / info->width,                (loc[5].y) / info->height,                         1.0f, 1.0f, 1.0f, 1.0f,
    };
    renderobject_t object = {0};
    object.vertices = vertices;
    object.indices = NULL;
    memcpy(object.position, position, sizeof(vec3_t));
    memcpy(object.scale, scale, sizeof(vec3_t));
    memcpy(object.rotation, rotation, sizeof(vec3_t));
    object.amountOfVertices = 36;
    object.rotationAngle = rotationAngle;
    rndr_draw_vertices_3d(&object, info->texID);
}

void rndr_draw_texture(vec3_t position, vec3_t scale, vec3_t rotation, float rotationAngle, atlas_t atlas, atlasloc_t loc){
    const atlasinfo_t* info = res_get_atlasdata_for_atlas(atlas);
    if(info->texID == 0){
        DEBUG_FAIL("couldn't get valid texture id for atlas %d\n", atlas);
        return;
    }

    float vertices[] = {
         1.0f,  1.0f,  0.0f,    (loc.x + loc.width) / info->width,  (loc.y + loc.height) / info->height,     1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  0.0f,    (loc.x + loc.width) / info->width,  (loc.y) / info->height,                  1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  0.0f,    (loc.x) / info->width,              (loc.y) / info->height,                  1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f,  0.0f,    (loc.x) / info->width,              (loc.y + loc.height) / info->height,     1.0f, 1.0f, 1.0f, 1.0f,
    };

    unsigned int indices[] = {
        0, 1, 2, 0, 2, 3
    };
    renderobject_t object = {0};
    object.vertices = vertices;
    object.indices = indices;
    memcpy(object.position, position, sizeof(vec3_t));
    memcpy(object.scale, scale, sizeof(vec3_t));
    memcpy(object.rotation, rotation, sizeof(vec3_t));
    object.amountOfVertices = 0;
    object.amountOfIndices = 6;
    object.rotationAngle = rotationAngle;

    rndr_draw_vertices_with_indices_3d(&object, info->texID);
}


void rndr_draw_texture2(vec3_t position, vec3_t scale, vec3_t rotation, float rotationAngle, atlas_t atlas, atlasloc_t loc){
    const atlasinfo_t* info = res_get_atlasdata_for_atlas(atlas);
    if(info->texID == 0){
        DEBUG_FAIL("couldn't get valid texture id for atlas %d\n", atlas);
        return;
    }

    float vertices[] = {
         1.0f,  1.0f,  0.0f,    (loc.x + loc.width) / info->width,  (loc.y + loc.height) / info->height,     1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  0.0f,    (loc.x + loc.width) / info->width,  (loc.y) / info->height,                  1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  0.0f,    (loc.x) / info->width,              (loc.y) / info->height,                  1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  0.0f,    (loc.x + loc.width) / info->width,  (loc.y + loc.height) / info->height,     1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  0.0f,    (loc.x) / info->width,              (loc.y) / info->height,                  1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f,  0.0f,    (loc.x) / info->width,              (loc.y + loc.height) / info->height,     1.0f, 1.0f, 1.0f, 1.0f,
    };
    renderobject_t object = {0};
    object.vertices = vertices;
    object.indices = NULL;
    memcpy(object.position, position, sizeof(vec3_t));
    memcpy(object.scale, scale, sizeof(vec3_t));
    memcpy(object.rotation, rotation, sizeof(vec3_t));
    object.amountOfVertices = 6;
    object.rotationAngle = rotationAngle;
    rndr_draw_vertices_3d(&object, info->texID);
}
