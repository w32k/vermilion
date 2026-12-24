#version 100

attribute vec3 vertexPos;
attribute vec2 texCoord;
attribute vec4 color;

uniform mat4 transform;
uniform mat4 perspective;
uniform mat4 view;

varying vec2 g_TexCoord;
varying vec4 g_Color;

void main(){
    g_TexCoord = vec2(texCoord.x, texCoord.y);
    g_Color = color;
    gl_Position = perspective * view * transform * vec4(vertexPos.x, vertexPos.y, vertexPos.z, 1.0);
}
