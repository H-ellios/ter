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

    Ref<Image> im = texture_value.ptr()->get_image();
    if (im.ptr()->is_compressed())
    {
        im.ptr()->decompress();
    }

    Vector2 size = texture_value.ptr()->get_size();

    Ref<Image> im_autocov = Image::create(size[0],size[1],im.ptr()->has_mipmaps(),im.ptr()->get_format());
    Ref<Image> im_acf = Image::create(size[0],size[1],im.ptr()->has_mipmaps(),im.ptr()->get_format());
    Ref<Image> im_cdf = Image::create(size[0],size[1],im.ptr()->has_mipmaps(),im.ptr()->get_format());

    TilingAndBlending::autocovariance(im_autocov , im_acf , im_cdf);

    Ref<Texture2D> autocov = ImageTexture::create_from_image(im_autocov);
    Ref<Texture2D> acf = ImageTexture::create_from_image(im_acf);
    Ref<Texture2D> cdf = ImageTexture::create_from_image(im_cdf);

    // if (im_autocov.ptr()->is_compressed())
    // {
    //     im_autocov.ptr()->decompress();
    // }
    // float cumul = 0;
    // std::cout << "size x : " << size[0] << std::endl;
    // for (int x = 0; x < size[0]; x++)
    // {
    //     for (int y = 0; y < size[1]; y++)
    //     {
    //         std::cout << "pixel couleur rouge : " << im_autocov.ptr()->get_pixel(x,y).r << std::endl;
    //         cumul += im_autocov.ptr()->get_pixel(x,y).r;
    //     }
    // }
    // std::cout << "cumul : " << cumul << std::endl;

    //Ref<Texture2D> acf = TilingAndBlending::calcul_ACF(autocov);
    // Ref<Texture2D> cdf = TilingAndBlending::calcul_CDF(acf);
    material_value.ptr()->set_shader_parameter("autocov",autocov.ptr());
    material_value.ptr()->set_shader_parameter("acf",acf.ptr());
    material_value.ptr()->set_shader_parameter("cdf",cdf.ptr());

}

void TilingAndBlending::_process(double delta) {
}

void TilingAndBlending::autocovariance(Ref<Image> im_autocov , Ref<Image> im_acf , Ref<Image> im_cdf){

    Ref<Image> im = texture_value.ptr()->get_image();
    if (im.ptr()->is_compressed())
    {
        im.ptr()->decompress();
    }

    Vector2 size = texture_value.ptr()->get_size();
    int height = size[0];
    int width = size[1];

    Color mean;

    float div = height*width;

    for (int x = 0; x < size[0]; x++)
    {
        for (int y = 0; y < size[1]; y++)
        {
            mean += im.ptr()->get_pixel(x,y) / div;
        }
    }
    mean.a = mean.a > 1 ? 1 : mean.a;
    mean.r = mean.r > 1 ? 1 : mean.r;
    mean.g = mean.g > 1 ? 1 : mean.g;
    mean.b = mean.b > 1 ? 1 : mean.b;

    //test de la couleur moyenne 
    std::cout << "Color moyenne r : " << mean.r << std::endl;
    std::cout << "Color moyenne g : " << mean.g << std::endl;
    std::cout << "Color moyenne b : " << mean.b << std::endl;

    // Tableau pour éviter les pertes de précision suite à set_pixel()
    Color autocovariance_pixel[height][width];
    Color pixel;
    Color current_pixel;
    float luminance;

    for (int i = 0; i < height; i++) // Début de la première boucle pour faire le calcul en chaque point 
    {
        for (int j = 0; j < width; j++)
        {
            pixel.a = 0; 
            pixel.r = 0; 
            pixel.g = 0;
            pixel.b = 0;

            current_pixel = im.ptr()->get_pixel(i,j);

            for (int k = 0; k < size[0]; k++) // Début de la deuxième boucle pour la phase
            {
                for (int l = 0; l < size[1]; l++)
                {
                    // Calcul de l'autocovariance entre un pixel et tous les autres pixels
                    pixel += (((current_pixel - mean) * (im.ptr()->get_pixel(k,l) - mean)) / div);
                }
            }
            pixel.a = 1.f;
            pixel.r = pixel.r > 1 ? 1 : pixel.r < 0 ? 0 : pixel.r;
            pixel.g = pixel.g > 1 ? 1 : pixel.g < 0 ? 0 : pixel.g;
            pixel.b = pixel.b > 1 ? 1 : pixel.b < 0 ? 0 : pixel.b;

            // Le pixel prend la luminance sur son premier canal 
            luminance = (pixel.r * 0.33) + (pixel.b * 0.33) + (pixel.g * 0.33);
            luminance = (luminance > 1) ? 1 : (luminance < 0) ? 0 : luminance;
            std::cout << "Luminance : " << luminance << std::endl;
            autocovariance_pixel[i][j].r = luminance;
            autocovariance_pixel[i][j].g = 0;
            autocovariance_pixel[i][j].b = 0;

            // std::cout << "Emplacement " << i << " , " << j << " :  " << autocovariance_pixel[i][j].r << std::endl;

            // Prendre la luminance et faire la normalisation de l'ACF 
            // A partir de ça faire un deuxième sampler2D contenant la cdf pour chaque pdf 
        }
    }

    float sum;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            sum += autocovariance_pixel[i][j].r;
        }
    }

    float cumul = 0.f;
    Color pixel_normalise;
    pixel.b = 0.f;
    pixel.g = 0.f;
    pixel.a = 1.f;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++) // Attention le set_pixel enlève certains pixels trop petits et cause une perte de précision
        {
            im_autocov.ptr()->set_pixel(i,j,autocovariance_pixel[i][j]);
            pixel_normalise.r = autocovariance_pixel[i][j].r / sum;
            
            im_acf.ptr()->set_pixel(i,j,pixel_normalise);
            // if (pixel.r > 0)
            // {
            //     std::cout << "pixel r : " << im_acf.ptr()->get_pixel(i,j).r << std::endl;
            // }
            cumul += pixel_normalise.r;
            pixel_normalise.r = cumul;
            im_cdf.ptr()->set_pixel(i,j,pixel_normalise);
        }
    }
    std::cout << "cumul = " << cumul << std::endl;
    std::cout << "sum : " << sum << std::endl;
    

    
    

    // Ref<Texture2D> autocov = ImageTexture::create_from_image(im_autocov);
    

    // Verification des couleurs de l'autocovariance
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
    //     }
    // }

    // return autocov;
}

Ref<Texture2D> TilingAndBlending::calcul_ACF(Ref<Texture2D> autocov){
    Ref<Image> im_autocov = autocov.ptr()->get_image();
    if (im_autocov.ptr()->is_compressed())
    {
        im_autocov.ptr()->decompress();
    }

    Vector2 size = autocov.ptr()->get_size();
    float mean = 0;
    float div = size[0]*size[1];
    Color pixel;
    float cumul = 0.f;

    Ref<Image> im_acf = Image::create(size[0],size[1],im_autocov.ptr()->has_mipmaps(),im_autocov.ptr()->get_format());


    for (int i = 0; i < size[0]; i++)
    {
        for (int j = 0; j < size[1]; j++)
        {
            mean += (im_autocov.ptr()->get_pixel(i,j).r);
        }
    }

    std::cout << "mean = " << mean << std::endl;

    int hauteur = size[0];
    int largeur = size[1];
    double tab[hauteur][largeur]; 
    
    for (int i = 0; i < size[0]; i++)
    {
        for (int j = 0; j < size[1]; j++)
        {
            pixel.r = im_autocov.ptr()->get_pixel(i,j).r / mean;
            pixel.a = 1.f;
            if (pixel.r > 0)
            {
                std::cout << "Normalise pixel couleur = " << pixel.r << std::endl;
            }
            tab[i][j] = pixel.r;
            if (tab[i][j] > 0){
                std::cout << "pixel couleur r : " << tab[i][j] << std::endl;
            }
            
            cumul += pixel.r;
            im_acf.ptr()->set_pixel(i,j,pixel);
            //std::cout << "ACF Couleur = " << im_acf.ptr()->get_pixel(i,j).r << std::endl;
        }
    }
    
    std::cout << "cumul1 = " << cumul << std::endl;
    Ref<Texture2D> acf = ImageTexture::create_from_image(im_acf);

    // im_acf = acf.ptr()->get_image();
    // if (im_acf.ptr()->is_compressed())
    // {
    //     im_acf.ptr()->decompress();
    // }

    for (int x = 0; x < size[0]; x++)
    {
        for (int y = 0; y < size[1]; y++)
        {
            std::cout << "pixel couleur r : " << tab[x][y] << std::endl;
        }
    }

    return acf;
}

Ref<Texture2D> TilingAndBlending::calcul_CDF(Ref<Texture2D> acf){
    Ref<Image> im_acf = acf.ptr()->get_image();
    if (im_acf.ptr()->is_compressed())
    {
        im_acf.ptr()->decompress();
    }

    Ref<Image> im_cdf = acf.ptr()->get_image();
    if (im_cdf.ptr()->is_compressed())
    {
        im_cdf.ptr()->decompress();
    }

    

    Vector2 size = acf.ptr()->get_size();
    Color cumul;

    for (int i = 0; i < size[0]; i++)
    {
        for (int j = 0; j < size[1]; j++)
        {
            cumul.r += im_acf.ptr()->get_pixel(i,j).r;
            cumul.a = 1.f;
            im_cdf.ptr()->set_pixel(i,j,cumul);
        }
    }

    std::cout << "cumul = " << cumul.r << std::endl;
    Ref<Texture2D> cdf = ImageTexture::create_from_image(im_cdf);

    return cdf;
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

