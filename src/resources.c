#include <resources.h>
#include <strings.h>
#include <renderer.h>
#include <stb_image.h>




static const char* atlasPaths[] = {
    [ATLAS_TERRAIN] = "assets/terrain.png",
    [ATLAS_ITEMS] = "assets/items.png"
};

static const atlasloc_t terrainResAtlasLoc[] = {
    [TERRAINRES_STONE] = {0, 0, 16, 16},
    [TERRAINRES_DIRT] = {16, 0, 16, 16},
    [TERRAINRES_GRASSSIDE] = {32, 0, 16, 16},
    [TERRAINRES_GRASSTOP] = {48, 0, 16, 16},
    [TERRAINRES_BEDROCK] = {64, 0, 16, 16},
    [TERRAINRES_COBBLESTONE] = {80, 0, 16, 16},
};

static atlasinfo_t atlasInfo[ATLAS_SIZE] = {0};

bool res_load_all_atlas_textures(){
    bool successWithoutErrors = true;
    for(int i = 0; i < ATLAS_SIZE; i++){
        int width, height, nrChannels = 0;
        uint8_t* data = stbi_load(atlasPaths[i], &width, &height, &nrChannels, 4);

        if(data == NULL){
            DEBUG_FAIL("can't load texture with path of %s (%d)\n", atlasPaths[i], i);
            successWithoutErrors = false;
            atlasInfo[i].texID = 0; // just to be safe
            continue;
        }
        atlasInfo[i].texID = rndr_load_texture(data, width, height);
        stbi_image_free(data);
        if(atlasInfo[i].texID == 0){
            DEBUG_FAIL("couldn't create a texture for atlas %d\n", i);
            successWithoutErrors = false;
        } else {
            DEBUG_PASS("loaded texture %s (%d) -> id %zu\n", atlasPaths[i], i, atlasInfo[i].texID);
            atlasInfo[i].width = (float)width;
            atlasInfo[i].height = (float)height;
            DEBUG_PASS("texture has width %.2f/%.2f\n", atlasInfo[i].width, atlasInfo[i].height);
        }
    }
    return successWithoutErrors;
}

void res_unload_all_atlas_textures(){
    for(int i = 0; i < ATLAS_SIZE; i++){
        if(atlasInfo[i].texID != 0){
            rndr_unload_texture(atlasInfo[i].texID);
        }
    }
}

// should i return a pointer or a copy of the struct?
// idk ill just do a pointer for now since its a bit better
const atlasloc_t* res_get_atlasloc_from_terrainres(terrainres_t res){
    if(res > TERRAINRES_NONE && res < TERRAINRES_SIZE){
        return &terrainResAtlasLoc[res];
    } else return NULL;
}

vhandle_t res_get_textureid_for_atlas(atlas_t atlas){
    if(atlas < ATLAS_SIZE){
        return atlasInfo[atlas].texID;
    } else return 0;
}

int res_get_width_for_atlas(atlas_t atlas){
    if(atlas < ATLAS_SIZE){
        return atlasInfo[atlas].width;
    } else return 0;
}

int res_get_height_for_atlas(atlas_t atlas){
    if(atlas < ATLAS_SIZE){
        return atlasInfo[atlas].height;
    } else return 0;
}

const atlasinfo_t* res_get_atlasdata_for_atlas(atlas_t atlas){
    if(atlas < ATLAS_SIZE){
        return &atlasInfo[atlas];
    } else return 0;
}
