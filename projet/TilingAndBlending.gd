extends TilingAndBlending

# Called when the node enters the scene tree for the first time.
func _ready():
	print(material_value.get_shader_parameter("pdfx"))
	print(material_value.get_shader_parameter("cdfx"))
	pass # Replace with function body.

# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta):
	pass
