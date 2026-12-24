#include <renderer.h>
#include <string.h>





// ugly temporary function
// will be removed when we eventually create a chunking system, so this disgusting mess of a function won't exist
void rndr_draw_cube(vec3_t position, vec3_t scale, vec3_t rotation, float rotationAngle, atlas_t atlas, atlasloc_t loc[]){
    const atlasinfo_t* info = res_get_atlasdata_for_atlas(atlas);
    if(info->texID == 0){
        DEBUG_FAIL("couldn't get valid texture id for atlas %d\n", atlas);
        return;
    }
    DEBUG_INFO("%f - %f\n", info->width, info->height);
    #ifdef GRAPHICS_GLES2
    #define TEXTOPX(texX) ((loc[(texX)].x + loc[(texX)].width) / info->width)
    #define TEXTOPY(texY) ((loc[(texY)].y + loc[(texY)].height) / info->height)
    #define TEXBOTTOMX(texX) ((loc[(texX)].x) / info->width)
    #define TEXBOTTOMY(texY) ((loc[(texY)].y) / info->height)
    #endif
    float vertices[] = {
        -1.0f, -1.0f, -1.0f,        TEXBOTTOMX(0), TEXTOPY(0),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f, -1.0f,        TEXTOPX(0),    TEXTOPY(0),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f, -1.0f,        TEXTOPX(0),    TEXBOTTOMY(0),         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f, -1.0f,        TEXTOPX(0),    TEXBOTTOMY(0),         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f, -1.0f,        TEXBOTTOMX(0), TEXBOTTOMY(0),         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,        TEXBOTTOMX(0), TEXTOPY(0),            1.0f, 1.0f, 1.0f, 1.0f,

        -1.0f,  1.0f,  1.0f,        TEXBOTTOMX(1), TEXBOTTOMY(1),         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f, -1.0f,        TEXTOPX(1),    TEXBOTTOMY(1),         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,        TEXTOPX(1),    TEXTOPY(1),            1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,        TEXTOPX(1),    TEXTOPY(1),            1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  1.0f,        TEXBOTTOMX(1), TEXTOPY(1),            1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f,  1.0f,        TEXBOTTOMX(1), TEXBOTTOMY(1),         1.0f, 1.0f, 1.0f, 1.0f,

        -1.0f, -1.0f,  1.0f,        TEXTOPX(2),    TEXTOPY(2),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  1.0f,        TEXBOTTOMX(2), TEXTOPY(2),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  1.0f,        TEXBOTTOMX(2), TEXBOTTOMY(2),         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  1.0f,        TEXBOTTOMX(2), TEXBOTTOMY(2),         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f,  1.0f,        TEXTOPX(2),    TEXBOTTOMY(2),         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  1.0f,        TEXTOPX(2),    TEXTOPY(2),            1.0f, 1.0f, 1.0f, 1.0f,

         1.0f,  1.0f,  1.0f,        TEXTOPX(3),    TEXBOTTOMY(3),         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f, -1.0f,        TEXBOTTOMX(3), TEXBOTTOMY(3),         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f, -1.0f,        TEXBOTTOMX(3), TEXTOPY(3),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f, -1.0f,        TEXBOTTOMX(3), TEXTOPY(3),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  1.0f,        TEXTOPX(3),    TEXTOPY(3),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  1.0f,        TEXTOPX(3),    TEXBOTTOMY(3),         1.0f, 1.0f, 1.0f, 1.0f,

        -1.0f, -1.0f, -1.0f,        TEXTOPX(4),    TEXTOPY(4),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f, -1.0f,        TEXBOTTOMX(4), TEXTOPY(4),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  1.0f,        TEXBOTTOMX(4), TEXBOTTOMY(4),         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  1.0f,        TEXBOTTOMX(4), TEXBOTTOMY(4),         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  1.0f,        TEXTOPX(4),    TEXBOTTOMY(4),         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,        TEXTOPX(4),    TEXTOPY(4),            1.0f, 1.0f, 1.0f, 1.0f,

        -1.0f,  1.0f, -1.0f,        TEXTOPX(5),    TEXTOPY(5),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f, -1.0f,        TEXBOTTOMX(5), TEXTOPY(5),            1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  1.0f,        TEXBOTTOMX(5), TEXBOTTOMY(5),         1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  1.0f,        TEXBOTTOMX(5), TEXBOTTOMY(5),         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f,  1.0f,        TEXTOPX(5),    TEXBOTTOMY(5),         1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f, -1.0f,        TEXTOPX(5),    TEXTOPY(5),            1.0f, 1.0f, 1.0f, 1.0f,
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


    #ifdef GRAPHICS_GLES2
    float topX = (loc.x + loc.width) / info->width;
    float topY = (loc.y + loc.height) / info->height;
    float bottomX = (loc.x) / info->width;
    float bottomY = (loc.y) / info->height;
    #endif
    float vertices[] = {
         1.0f,  1.0f,  0.0f,    bottomX,  bottomY,     1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  0.0f,    bottomX,  topY,        1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  0.0f,    topX,     topY,        1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f,  0.0f,    topX,     bottomY,     1.0f, 1.0f, 1.0f, 1.0f,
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
    #ifdef GRAPHICS_GLES2
    float topX = (loc.x + loc.width) / info->width;
    float topY = (loc.y + loc.width) / info->height;
    float bottomX = (loc.x) / info->width;
    float bottomY = (loc.y) / info->height;
    #endif

    float vertices[] = {
         1.0f,  1.0f,  0.0f,    bottomX,    bottomY,     1.0f, 1.0f, 1.0f, 1.0f,
         1.0f, -1.0f,  0.0f,    bottomX,    topY,                  1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  0.0f,    topX, topY,                  1.0f, 1.0f, 1.0f, 1.0f,
         1.0f,  1.0f,  0.0f,    bottomX,    bottomY,     1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f,  0.0f,    topX, topY,                  1.0f, 1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f,  0.0f,    topX, bottomY,     1.0f, 1.0f, 1.0f, 1.0f,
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
