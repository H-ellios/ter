#ifndef __TILING_AND_BLENDING_H___
#define __TILING_AND_BLENDING_H___

#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/shader_material.hpp>
#include <godot_cpp/classes/compressed_texture2d.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/image.hpp>
#include <godot_cpp/classes/image_texture.hpp>

using namespace godot;

class TilingAndBlending : public MeshInstance3D {
    GDCLASS(TilingAndBlending, MeshInstance3D)
protected:
	static void _bind_methods();
    Ref<ShaderMaterial> material_value;
    Ref<CompressedTexture2D> texture_value;
    Ref<Texture2D> autocov;
    Ref<Texture2D> acf;
    PackedFloat32Array pdfx_toShader;
    PackedFloat32Array pdfy_toShader;
    PackedFloat32Array cdfx_toShader;
    PackedFloat32Array cdfy_toShader;
    PackedFloat32Array cdfx_inverse_toShader;
    PackedFloat32Array cdfy_inverse_toShader;
    int nb_elem;

public:

    void _ready() override;
    void _process(double delta) override;

    // Fonction qui calcule les trois images d'autocovariance , autocovariance normalisé (PDF) et CDF
    void autocovariance();

    // Fonction non utilisée à cause de la perte de précision
    Ref<Texture2D> calcul_ACF(Ref<Texture2D> autocov);

    // Fonction non utilisée à cause de la perte de précision
    Ref<Texture2D> calcul_CDF(Ref<Texture2D> acf);

    Ref<ShaderMaterial> get_material();
    void set_material(Ref<ShaderMaterial> mat);

    Ref<CompressedTexture2D> get_texture();
    void set_texture(Ref<CompressedTexture2D> tex);
};

#endif