#ifndef RESOURCES_H_INCLUDED
#define RESOURCES_H_INCLUDED



#include <vermilion.h>


typedef enum terrainres {
    TERRAINRES_NONE,
    TERRAINRES_STONE,
    TERRAINRES_DIRT,
    TERRAINRES_GRASSSIDE,
    TERRAINRES_GRASSTOP,
    TERRAINRES_BEDROCK,
    TERRAINRES_COBBLESTONE,
    TERRAINRES_SIZE
} terrainres_t;

typedef enum atlas {
    ATLAS_TERRAIN,
    ATLAS_ITEMS,
    ATLAS_SIZE
} atlas_t;

typedef struct atlasloc {
    uint32_t x;
    uint32_t y;
    uint32_t width;
    uint32_t height;
} atlasloc_t;

typedef struct atlasinfo {
    vhandle_t texID;
    float width;
    float height;
} atlasinfo_t;


bool res_load_all_atlas_textures();
void res_unload_all_atlas_textures();
const atlasloc_t* res_get_atlasloc_from_terrainres(terrainres_t res);
vhandle_t res_get_textureid_for_atlas(atlas_t atlas);
int res_get_width_for_atlas(atlas_t atlas);
int res_get_height_for_atlas(atlas_t atlas);
const atlasinfo_t* res_get_atlasdata_for_atlas(atlas_t atlas);

#endif
