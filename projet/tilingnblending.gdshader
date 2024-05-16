shader_type spatial;

uniform sampler2D ma_texture;
uniform sampler2D autocov;
uniform sampler2D acf;

uniform float pdfx[128];
uniform float pdfy[128];
uniform float cdfx[128];
uniform float cdfy[128];
uniform double cdfx_inverse[128];
uniform  cdfy_inverse[128];
uniform int nb_elem;

// Decorrelated color space vectors and origin
// uniform vec3 _colorSpaceVector1;
// uniform vec3 _colorSpaceVector2;
// uniform vec3 _colorSpaceVector3;
// uniform vec3 _colorSpaceOrigin;

const vec2 quadVertices[4] = vec2[4]( vec2( -1.0, -1.0), vec2( 1.0, -1.0), vec2( -1.0, 1.0), vec2( 1.0, 1.0));
const vec2 quadUVs[4] = vec2[4]( vec2( -1.0, 1.0), vec2( 1.0, 1.0), vec2( -1.0, -1.0), vec2( 1.0, -1.0));

// vec3 ReturnToOriginalColorSpace(vec3 color)
// {
// 	vec3 result = 
// 		_colorSpaceOrigin +
// 		_colorSpaceVector1 * color.r +
// 		_colorSpaceVector2 * color.g +
// 		_colorSpaceVector3 * color.b;
// 	return result;
// }


// Compute local triangle barycentric coordinates and vertex IDs
void TriangleGrid(vec2 uv,
	out float w1, out float w2, out float w3,
	out ivec2 vertex1, out ivec2 vertex2, out ivec2 vertex3)
{
	// Scaling of the input
	uv *= 3.464; // 2 * sqrt(3)

	// Skew input space into simplex triangle grid
	const mat2 gridToSkewedGrid = mat2(vec2(1.0, 0.0), vec2(-0.57735027, 1.15470054));
	vec2 skewedCoord = gridToSkewedGrid * uv;

	// Compute local triangle vertex IDs and local barycentric coordinates
	ivec2 baseId = ivec2(floor(skewedCoord));
	vec3 temp = vec3(fract(skewedCoord), 0);
	temp.z = 1.0 - temp.x - temp.y;
	if (temp.z > 0.0)
	{
		w1 = temp.z;
		w2 = temp.y;
		w3 = temp.x;
		vertex1 = baseId;
		vertex2 = baseId + ivec2(0, 1);
		vertex3 = baseId + ivec2(1, 0);
	}
	else
	{
		w1 = -temp.z;
		w2 = 1.0 - temp.y;
		w3 = 1.0 - temp.x;
		vertex1 = baseId + ivec2(1, 1);
		vertex2 = baseId + ivec2(1, 0);
		vertex3 = baseId + ivec2(0, 1);
	}
}

vec2 hash(vec2 p)
{
	return fract(sin((p) * mat2(vec2(127.1, 311.7),vec2(269.5, 183.3)))*43758.5453);
}

float inverse_cdfx(float pos)
{
	int ipos = int(pos*128);
	float cdf_pos = cdfx[ipos];

	int search = int(nb_elem/pow(2,1));
	int increment = 0;

	for(int i = 1 ; i < 8 ; i++){
		increment = int(nb_elem/pow(2,i+1));
		if(cdfx_inverse[search] > cdf_pos)
		{
			search = search - increment;
		}
		else if(cdfx_inverse[search] < cdf_pos)
		{
			search = search + increment;
		}
	}

	return cdfx[search];
}

float inverse_cdfy(float pos)
{
	int ipos = int(pos*128);
	float cdf_pos = cdfy[ipos];

	int search = int(nb_elem/pow(2,1));
	int increment = 0;

	for(int i = 1 ; i < 8 ; i++){
		increment = int(nb_elem/pow(2,i+1));
		if(cdfy_inverse[search] > cdf_pos)
		{
			search = search - increment;
		}
		else if(cdfy_inverse[search] < cdf_pos)
		{
			search = search + increment;
		}
	}
	return cdfy[search];
}


// By-Example procedural noise at uv
vec3 ByExampleProceduralNoise(vec2 uv)
{
	// Get triangle info
	float w1, w2, w3;
	ivec2 ivertex1, ivertex2, ivertex3;
	TriangleGrid(uv, w1, w2, w3, ivertex1, ivertex2, ivertex3);

	vec2 vertex1,vertex2,vertex3;

	vertex1 = vec2(ivertex1);
	vertex2 = vec2(ivertex2);
	vertex3 = vec2(ivertex3);
		
	// Assign random offset to each triangle vertex
	vec2 uv1_random = hash(vertex1);
	vec2 uv2_random = hash(vertex2);
	vec2 uv3_random = hash(vertex3);

	vec2 cdf_vertex1 = vec2(inverse_cdfx(uv1_random.x) , inverse_cdfy(uv1_random.y));
	vec2 cdf_vertex2 = vec2(inverse_cdfx(uv2_random.x) , inverse_cdfy(uv2_random.y));
	vec2 cdf_vertex3 = vec2(inverse_cdfx(uv3_random.x) , inverse_cdfy(uv3_random.y));

	vec2 uv1 = uv + cdf_vertex1;
	vec2 uv2 = uv + cdf_vertex2;
	vec2 uv3 = uv + cdf_vertex3;

	// Precompute UV derivatives 
	vec2 duvdx = dFdx(uv);
	vec2 duvdy = dFdy(uv);

	// Fetch Gaussian input
	vec3 G1 = texture(ma_texture, uv1).rgb;
	vec3 G2 = texture(ma_texture, uv2).rgb;
	vec3 G3 = texture(ma_texture, uv3).rgb;

	// Variance-preserving blending
	vec3 G = w1*G1 + w2*G2 + w3*G3;
	G = G - vec3(0.5);
	G = G * inversesqrt(w1*w1 + w2*w2 + w3*w3);
	G = G + vec3(0.5);
	
	// // Original color space
	// color = ReturnToOriginalColorSpace(color);

	return G;
}

void vertex() {
	// Display quad only on right hand side of the screen in split screen mode
	vec4 pos = vec4(quadVertices[VERTEX_ID], 0.0, 1.0);
	pos.x = clamp(pos.x, -1.0f , 1.0f);
	vec2 texcoord = quadUVs[VERTEX_ID];
	texcoord.x = clamp(texcoord.x, -1.0f , 1.0f);

	POSITION = pos;
	UV = texcoord;
}

void fragment() {
	ALBEDO = ByExampleProceduralNoise(UV);
}

//void light() {
	// Called for every pixel for every light affecting the material.
	// Uncomment to replace the default light processing function with this one.
//}
