#include "tiling_and_blending.h"

void TilingAndBlending::_bind_methods() {
    ClassDB::bind_method(D_METHOD("get_material"),&TilingAndBlending::get_material);
    ClassDB::bind_method(D_METHOD("set_material", "material"),&TilingAndBlending::set_material);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT , "material_value" , PROPERTY_HINT_RESOURCE_TYPE , "ShaderMaterial") , "set_material" , "get_material");

    ClassDB::bind_method(D_METHOD("get_texture"),&TilingAndBlending::get_texture);
    ClassDB::bind_method(D_METHOD("set_texture", "tex"),&TilingAndBlending::set_texture);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT , "texture_value" , PROPERTY_HINT_RESOURCE_TYPE , "Texture2D") , "set_texture" , "get_texture");
}

void TilingAndBlending::_ready() {
    ResourceLoader loader;
    texture_value = loader.load("res://textures/Bricks/Brick 6 - 128x128.png");
    material_value = TilingAndBlending::get_material_override();
    material_value.ptr()->set_shader_parameter("ma_texture" , texture_value.ptr());
    Ref<Texture2D> autocov = TilingAndBlending::autocovariance();

    Ref<Image> im_autocov = autocov.ptr()->get_image();
    if (im_autocov.ptr()->is_compressed())
    {
        im_autocov.ptr()->decompress();
    }

    Vector2 size = autocov.ptr()->get_size();
    std::cout << "size x : " << size[0] << std::endl;
    // for (int x = 0; x < size[0]; x++)
    // {
    //     for (int y = 0; y < size[1]; y++)
    //     {
    //         Color pixel = im_autocov.ptr()->get_pixel(x,y);
    //         std::cout << "pixel couleur r : " << pixel.r << std::endl;
    //         std::cout << "pixel couleur g : " << pixel.g << std::endl;
    //         std::cout << "pixel couleur b : " << pixel.b << std::endl;
    //     }
    // }

    material_value.ptr()->set_shader_parameter("autocov",autocov.ptr());
}

void TilingAndBlending::_process(double delta) {
}

Ref<Texture2D> TilingAndBlending::autocovariance(){

    Ref<Image> im = texture_value.ptr()->get_image();
    if (im.ptr()->is_compressed())
    {
        im.ptr()->decompress();
    }

    Ref<Image> im_autocov = texture_value.ptr()->get_image();
    if (im_autocov.ptr()->is_compressed())
    {
        im_autocov.ptr()->decompress();
    }

    Vector2 size = texture_value.ptr()->get_size();
    Color mean;

    for (int x = 0; x < size[0]; x++)
    {
        for (int y = 0; y < size[1]; y++)
        {
            mean += im.ptr()->get_pixel(x,y) * 255;
        }
    }

    float div = size[0]*size[1];



    mean = mean/div;
    mean.a = mean.a > 255 ? 255 : mean.a;
    mean.r = mean.r > 255 ? 255 : mean.r;
    mean.g = mean.g > 255 ? 255 : mean.g;
    mean.b = mean.b > 255 ? 255 : mean.b;
    std::cout << "Color moyenne r : " << mean.r << std::endl;
    std::cout << "Color moyenne g : " << mean.g << std::endl;
    std::cout << "Color moyenne b : " << mean.b << std::endl;



    Color pixel;
    Color current_pixel;

    for (int i = 0; i < size[0]; i++) // Début de la première boucle pour faire le calcul en chaque point 
    {
        for (int j = 0; j < size[1]; j++)
        {
            pixel.a = 0; // faire gaffe avec 8 bits faire un ternaire
            pixel.r = 0; 
            pixel.g = 0;
            pixel.b = 0;

            current_pixel = im.ptr()->get_pixel(i,j) * 255;

            for (int k = 0; k < size[0]; k++) // Début de la deuxième boucle pour la phase
            {
                
                for (int l = 0; l < size[1]; l++)
                {
                    pixel += (current_pixel - mean) * (im.ptr()->get_pixel(k,l) * 255 - mean);
                }
                
            }
            pixel = pixel/div;
            pixel.a = pixel.a > 255 ? 255 : pixel.a < 0 ? 0 : pixel.a;
            pixel.r = pixel.r > 255 ? 255 : pixel.r < 0 ? 0 : pixel.r;
            pixel.g = pixel.g > 255 ? 255 : pixel.g < 0 ? 0 : pixel.g;
            pixel.b = pixel.b > 255 ? 255 : pixel.b < 0 ? 0 : pixel.b;

            pixel = pixel/255.f;
            //std::cout << "pixel couleur r : " << pixel.r << std::endl;
            im_autocov.ptr()->set_pixel(i,j,pixel); // division de la couleur par le nombre total d'éléments
        }
        
    }
    Ref<Texture2D> autocov = ImageTexture::create_from_image(im_autocov);

    // // Verification des couleurs de l'autocovariance
    // im_autocov = autocov.ptr()->get_image();
    // if (im_autocov.ptr()->is_compressed())
    // {
    //     im_autocov.ptr()->decompress();
    // }


    // for (int x = 0; x < size[0]; x++)
    // {
    //     for (int y = 0; y < size[1]; y++)
    //     {
    //         Color pixel = im_autocov.ptr()->get_pixel(x,y);
    //         std::cout << "pixel couleur r : " << pixel.r << std::endl;
    //         std::cout << "pixel couleur g : " << pixel.g << std::endl;
    //         std::cout << "pixel couleur b : " << pixel.b << std::endl;
    //     }
    // }
    return autocov;
}


Ref<ShaderMaterial> TilingAndBlending::get_material(){
    return material_value;
}

void TilingAndBlending::set_material(Ref<ShaderMaterial> material){
    material_value = material;
}

Ref<CompressedTexture2D> TilingAndBlending::get_texture(){
    return texture_value;
}

void TilingAndBlending::set_texture(Ref<CompressedTexture2D> tex){
    texture_value = tex;
}

