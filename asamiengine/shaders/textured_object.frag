varying lowp vec2 textureCoordinate;

uniform sampler2D texture0;

void main() {

	vec4 fragColor = texture( texture0, textureoordinate );		
	gl_FragColor = fragColor;
}