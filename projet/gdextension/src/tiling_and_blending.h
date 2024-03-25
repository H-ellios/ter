#ifndef __TILING_AND_BLENDING_H___
#define __TILING_AND_BLENDING_H___

#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/shader_material.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/image.hpp>

using namespace godot;

class TilingAndBlending : public MeshInstance3D {
    GDCLASS(TilingAndBlending, MeshInstance3D)
protected:
	static void _bind_methods();
    Ref<ShaderMaterial> material_value;
    Ref<Texture2D> tex_value;

public:

    void _ready() override;
    void _process(double delta) override;

    Ref<Texture2D> autocovariance();

    Ref<ShaderMaterial> get_material();
    void set_material(Ref<ShaderMaterial> mat);

    Ref<Texture2D> get_texture();
    void set_texture(String s);
};

#endif