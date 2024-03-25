#include "tiling_and_blending.h"

void TilingAndBlending::_bind_methods() {
    ClassDB::bind_method(D_METHOD("get_material"),&TilingAndBlending::get_material);
    ClassDB::bind_method(D_METHOD("set_material", "material"),&TilingAndBlending::set_material);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT , "material_value" , PROPERTY_HINT_RESOURCE_TYPE , "Material") , "set_material" , "get_material");

    ClassDB::bind_method(D_METHOD("get_texture"),&TilingAndBlending::get_texture);
    ClassDB::bind_method(D_METHOD("set_texture", "s"),&TilingAndBlending::set_texture);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT , "texture_value" , PROPERTY_HINT_RESOURCE_TYPE , "Texture2D") , "set_texture" , "get_texture");
}

void TilingAndBlending::_ready() {
    ResourceLoader* loader;
    tex_value = loader->load("./bois.jpeg");
    // material_value.ptr()->set_shader_parameter("ma_texture" , tex_value.ptr());
    // Ref<Texture2D> autocov = TilingAndBlending::autocovariance();

}

void TilingAndBlending::_process(double delta) {
}

Ref<Texture2D> TilingAndBlending::autocovariance(){

    Ref<Texture2D> autocov = tex_value;

    Vector2 size = tex_value.ptr()->get_size();
    Color mean;

    for (int i = 0; i < size[0]; i++)
    {
        for (int j = 0; j < size[1]; j++)
        {
            mean += tex_value.ptr()->get_image().ptr()->get_pixel(i,j);
        }
    }

    mean = mean/(size[0]*size[1]);

    Color pixel;
    Color current_pixel;

    for (int i = 0; i < size[0]; i++) // Début de la première boucle pour faire le calcul en chaque point 
    {
        for (int j = 0; j < size[1]; j++)
        {
            pixel.a = 0;
            pixel.r = 0;
            pixel.g = 0;
            pixel.b = 0;

            current_pixel = tex_value.ptr()->get_image().ptr()->get_pixel(i,j);

            for (int k = 0; k < size[0]; i++) // Début de la deuxième boucle pour la phase
            {
                for (int l = 0; l < size[1]; j++)
                {
                    pixel += (current_pixel - mean) * (tex_value.ptr()->get_image().ptr()->get_pixel(k,l) - mean);
                }
                
            }
            autocov.ptr()->get_image().ptr()->set_pixel(i,j,pixel/(size[0]*size[1])); // division de la couleur par le nombre total d'éléments
        }
        
    }
    return autocov;
}


Ref<ShaderMaterial> TilingAndBlending::get_material(){
    return material_value;
}

void TilingAndBlending::set_material(Ref<ShaderMaterial> material){
    material_value = material;
}

Ref<Texture2D> TilingAndBlending::get_texture(){
    return tex_value;
}

void TilingAndBlending::set_texture(String s){
    ResourceLoader* loader;
    tex_value = loader->load(s);
}

