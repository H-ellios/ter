#ifndef __TILING_AND_BLENDING_H___
#define __TILING_AND_BLENDING_H___

#include <godot_cpp/classes/mesh_instance3d.hpp>

using namespace godot;

class TilingAndBlending : public MeshInstance3D {
    GDCLASS(TilingAndBlending, MeshInstance3D)
protected:
	static void _bind_methods();

public:
    void _ready() override;
    void _process(double delta) override;
};

#endif
