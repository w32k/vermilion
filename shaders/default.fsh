#version 100

precision mediump float;

varying vec2 g_TexCoord;
varying vec4 g_Color;

uniform sampler2D texture;

void main(){
    gl_FragColor = texture2D(texture, g_TexCoord) * g_Color;
}
