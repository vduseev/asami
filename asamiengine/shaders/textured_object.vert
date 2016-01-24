attribute	highp	vec3 positionAttribute;
attribute	highp	vec3 normalAttribute;
attribute	lowp	vec2 textureCoordinateAttribute;

varying		lowp	vec2 textureCoordinate;

uniform		highp	mat4 finalMatrix;
uniform		highp	mat4 worldMatrix;

void main() {

    textureCoordinate = textureCoordinateAttribute;
	
	vec4 pos = vec4( positionAttribute.xyz, 1.0 );
	
	gl_Position = finalMatrix * pos;
}