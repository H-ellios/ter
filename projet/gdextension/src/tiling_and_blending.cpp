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
    texture_value = loader.load("res://textures/Bricks/brick_128.png");
    material_value = TilingAndBlending::get_material_override();
    material_value.ptr()->set_shader_parameter("ma_texture" , texture_value.ptr());

    TilingAndBlending::autocovariance();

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
    material_value.ptr()->set_shader_parameter("autocov",autocov.ptr());
    material_value.ptr()->set_shader_parameter("acf",acf.ptr());
    material_value.ptr()->set_shader_parameter("pdfx",pdfx_toShader);
    material_value.ptr()->set_shader_parameter("pdfy",pdfy_toShader);
    material_value.ptr()->set_shader_parameter("cdfx",cdfx_toShader);
    material_value.ptr()->set_shader_parameter("cdfy",cdfy_toShader);
    material_value.ptr()->set_shader_parameter("cdfx_inverse",cdfx_inverse_toShader);
    material_value.ptr()->set_shader_parameter("cdfy_inverse",cdfy_inverse_toShader);
    material_value.ptr()->set_shader_parameter("nb_elem" , nb_elem);

}

void TilingAndBlending::_process(double delta) {
}

void TilingAndBlending::autocovariance(){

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

    Ref<Image> im_pdf = texture_value.ptr()->get_image();
    if (im_pdf.ptr()->is_compressed())
    {
        im_pdf.ptr()->decompress();
    }

    Vector2 size = texture_value.ptr()->get_size();
    int height = size[0];
    int width = size[1];

    nb_elem = size[0];

    float mean;

    float div = height*width;

    for (int x = 0; x < height; x++)
    {
        for (int y = 0; y < width; y++)
        {
            mean += im.ptr()->get_pixel(x,y).get_luminance() / div;
        }
    }
    //mean = mean > 1 ? 1 : mean;

    //test de la couleur moyenne 
    std::cout << "Luminance moyenne  : " << mean << std::endl;

    // Tableau pour éviter les pertes de précision suite à set_pixel()
    Color autocovariance_pixel[height][width];
    float pixel;
    float current_pixel;

    for (int k = 0; k < height; k++) // Début de la première boucle pour faire le calcul en chaque point 
    {
        for (int l = 0; l < width; l++)
        {
            pixel = 0; 

            for (int i = 0; i < height;i++) // Début de la deuxième boucle pour la phase
            {
                for (int j = 0; j < width; j++)
                {

                    current_pixel = im.ptr()->get_pixel(i,j).get_luminance();
                    // Calcul de l'autocovariance entre un pixel et tous les autres pixels
                    // Inversion de x et y ? 
                    pixel += (((current_pixel - mean) * (im.ptr()->get_pixel((i+k) % height,(j+l) % width).get_luminance() - mean)) / div);
                }
            }
            pixel = pixel < 0 ? 0 : pixel;

            // Le pixel prend la luminance sur son premier canal 
            //std::cout << "Luminance : " << pixel << std::endl;
            autocovariance_pixel[k][l].r = pixel;
            autocovariance_pixel[k][l].g = 0.f;
            autocovariance_pixel[k][l].b = 0.f;
            autocovariance_pixel[k][l].a = 1.f;

            //std::cout << "Emplacement " << k << " , " << l << " :  " << autocovariance_pixel[k][l].r << std::endl;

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

    float cumul_pdfx = 0.f;
    float cumul_pdfy = 0.f;
    Color pixel_normalise;
    pixel_normalise.r = 0.f;
    pixel_normalise.g = 0.f;
    pixel_normalise.b = 0.f;
    pixel_normalise.a = 1.f;
    pixel = 0.f;

    float pdfx[nb_elem];
    float pdfy[nb_elem];
    float cdfx[nb_elem];
    float cdfy[nb_elem];
    float cdfx_inverse[nb_elem];
    float cdfy_inverse[nb_elem];
    

    for (int i = 0; i < height; i++)
    {
        cumul_pdfx = 0.f;
        for (int j = 0; j < width; j++) // Attention le set_pixel enlève certains pixels trop petits et cause une perte de précision
        {
            im_autocov.ptr()->set_pixel(i,j,autocovariance_pixel[i][j] * 1000);
            pixel_normalise.r = autocovariance_pixel[i][j].r / sum;
            
            im_pdf.ptr()->set_pixel(i,j,pixel_normalise * 1000);
            // if (pixel_normalise.r > 0)
            // {
            //     std::cout << "pixel r : " << pixel_normalise.r << std::endl;
            // }
            cumul_pdfx += pixel_normalise.r;
        }
        pdfx[i] = cumul_pdfx;
        pdfx_toShader.append(pdfx[i]);
    }

    autocov = ImageTexture::create_from_image(im_autocov);
    acf = ImageTexture::create_from_image(im_pdf);

    for (int j = 0; j < width; j++)
    {
        cumul_pdfy = 0.f;
        for (int i = 0; i < height; i++)
        {
            cumul_pdfy += (autocovariance_pixel[i][j].r / sum);
        }
        pdfy[j] = cumul_pdfy;
        pdfy_toShader.append(pdfy[j]);
        std::cout << "Cumul PDF x i = " << j << " cumul = " << cumul_pdfy << std::endl; 
    }

    float cumul_cdfx = 0.f;
    float cumul_cdfy = 0.f;

    for (int i = 0; i < nb_elem; i++)
    {
        cumul_cdfx += (float)pdfx[i];
        cumul_cdfy += (float)pdfy[i];
        cdfx[i] = cumul_cdfx;
        cdfy[i] = cumul_cdfy;
        cdfx_toShader.append(cdfx[i]);
        cdfy_toShader.append(cdfy[i]);
        cdfx_inverse[i] = 0;
        cdfy_inverse[i] = 0;
    }

    float x_flot = 0;
    float y_flot = 0;

    for(int i = 0; i < nb_elem ; i++){
        for (int j = 0; j < nb_elem; j++)
        {
            x_flot = (float)i/127.f;
            y_flot = (float)j/127.f;
            if (cdfx[i] > y_flot)
            {
                if (cdfx_inverse[j] == 0)
                {
                    cdfx_inverse[j] = x_flot;
                }
            }
            if(cdfy[i] > y_flot)
            {
                if (cdfy_inverse[j] == 0)
                {
                    cdfy_inverse[j] = x_flot;
                }
            }
        }
    }

    for (int i = 0; i < nb_elem; i++)
    {
        cdfx_inverse_toShader.append(cdfx_inverse[i]);
        cdfy_inverse_toShader.append(cdfy_inverse[i]);
        std::cout << "Cdfy Inverse de : " << i << " égal : " << cdfy_inverse[i] << std::endl;
    }

    std::cout << "Somme : " << sum << std::endl;
    
}

// Fonctions abandonnée à cause de la perte de donnée lors du set_pixel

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

