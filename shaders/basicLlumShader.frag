#version 330 core
vec3 fcolor;

out vec4 FragColor;

// variables in del vertex shader
in vec3 mat_amb;
in vec3 mat_diff;
in vec3 mat_spec;
in float mat_shin;

in vec3 Vertex;
in vec3 normalSCO;

//uniforms
uniform vec3 llumAmbient;
uniform vec3 posicioFocus;
uniform vec3 colFocus;

uniform vec4 posFocus[4];
uniform vec3 colFocusSubmari[4];
uniform bool focusApagat[4];

uniform vec4 posAntena;
uniform bool pintaSubmari2Cop;
uniform bool pintaPrisma;

uniform mat4 proj;
uniform mat4 view;
uniform mat4 TG;


// 2D Random
float random (in vec2 st) {
    return fract(sin(dot(st.xy,
                         vec2(12.9898,78.233)))
                 * 43758.5453123);
}

// 2D Noise based on Morgan McGuire @morgan3d
// https://www.shadertoy.com/view/4dS3Wd
float noise (in vec2 st) {
    vec2 i = floor(st);
    vec2 f = fract(st);

    // Four corners in 2D of a tile
    float a = random(i);
    float b = random(i + vec2(1.0, 0.0));
    float c = random(i + vec2(0.0, 1.0));
    float d = random(i + vec2(1.0, 1.0));

    // Smooth Interpolation

    // Cubic Hermine Curve.  Same as SmoothStep()
    vec2 u = f*f*(3.0-2.0*f);
    // u = smoothstep(0.,1.,f);

    // Mix 4 coorners percentages
    return mix(a, b, u.x) +
            (c - a)* u.y * (1.0 - u.x) +
            (d - b) * u.x * u.y;
}


vec3 Ambient() {
    return llumAmbient * mat_amb;
}

// vec3 L = llum
// la normal ha d'estar en un sistema de coord observador
vec3 Difus (vec3 NormSCO, vec3 L, vec3 colFocus)
{
    // Tant sols retorna el terme difús
    // S'assumeix que els vectors que es reben com a paràmetres estan normalitzats
    vec3 colRes = vec3(0);
    // Càlcul component difusa, si n'hi ha
    if (dot (L, NormSCO) > 0) // si el cos és 0 o - no hem de fer res
      colRes = colFocus * mat_diff * dot (L, NormSCO);
    return (colRes);
}

vec3 Especular (vec3 NormSCO, vec3 L, vec4 vertSCO, vec3 colFocus)
{
    // Tant sols retorna el terme especular!
    // Els vectors rebuts com a paràmetres (NormSCO i L) estan normalitzats
    vec3 colRes = vec3 (0);
    // Si la llum ve de darrera o el material és mate no fem res
    if ((dot(NormSCO,L) < 0) || (mat_shin == 0))
      return colRes;  // no hi ha component especular

    // Calculem vector R de reflex i vect de visualitzacio V
    vec3 R = reflect(-L, NormSCO); // equival a: 2.0*dot(NormSCO,L)*NormSCO - L; es negatiu pq es la reflexio
    vec3 V = normalize(-vertSCO.xyz); // perquè la càmera està a (0,0,0) en SCO

    if (dot(R, V) < 0)
      return colRes;  // no hi ha component especular

    // Calculem i retornem la component especular
    float shine = pow(max(0.0, dot(R, V)), mat_shin);
    return (mat_spec * colFocus * shine);
}


void main()
{
    if ( pintaSubmari2Cop == false && mat_diff == vec3 (0,0,1) ){ // és el primer cop i és un vidre

        discard;
    } else if ( pintaSubmari2Cop == true && mat_diff != vec3 (0,0,1)) { // és el segon cop que pintem i és sòlid

        discard;
    }

    // CÀLCUL PEL FOCUS CENTRAL

    vec4 posFocusSCO = view * vec4 (posicioFocus, 1.0);
    vec4 vertexSCO = view * TG * vec4 (Vertex, 1.0);
    vec3 L_SCO = normalize(posFocusSCO.xyz - vertexSCO.xyz);

    // CALCUL FCOLOR
    fcolor = Ambient() + Difus(normalSCO, L_SCO, colFocus) + Especular(normalSCO, L_SCO, vertexSCO, colFocus);

//-------------------------------------------------------------------------------------

    // CÀLCULS PELS FOCUS 1-4

    float angleMax = radians(8.0);
    float cosAngleMax = cos(angleMax);

    for ( int i = 0; i < 4; i++ ){

        if (focusApagat[i] == false ) { // si el focus esta apagat no es fa res

            posFocusSCO = posFocus[i];

            L_SCO = (posFocusSCO.xyz - vertexSCO.xyz);


            if ( sqrt( pow(L_SCO.x,2)+pow(L_SCO.y,2)+ pow(L_SCO.z,2)) < 0.5){

                L_SCO = normalize(L_SCO);

                fcolor += Difus(normalSCO, L_SCO, colFocusSubmari[i]) + Especular(normalSCO, L_SCO, vertexSCO, colFocusSubmari[i]);
            }

            L_SCO = normalize(L_SCO);
            vec3 dirFocus = normalize( posFocusSCO.xyz - posAntena.xyz );

            vec3 toVertex = normalize(vertexSCO.xyz - posFocusSCO.xyz);

            float cosAlpha = dot(dirFocus, toVertex);

            // Si el punt està dins del con del focus
            float beta = 0.0;

            if (cosAngleMax < cosAlpha) {

                beta = (cosAlpha - cosAngleMax) / (1.0 - cosAngleMax);
            }
            fcolor += beta * ( Difus(normalSCO, L_SCO, colFocusSubmari[i]) + Especular(normalSCO, L_SCO, vertexSCO, colFocusSubmari[i]) );
        }
    }

    // CÀLCUL FOCUS LLARGA DISTANCIA

    if (pintaPrisma){

        for (int i = 0; i < 4; i++) {

            if (focusApagat[i] == false ) {

                vec4 vertexCCOO = proj * vertexSCO;
                vec4 posAntenaCCOO = proj * posAntena;

                vec4 posFocusCCOO = proj * posFocus[i];
                posFocusSCO = posFocus[i];

                vec2 dirFocus = normalize(posFocusCCOO.xy/posFocusCCOO.w - posAntenaCCOO.xy/posAntenaCCOO.w );
                vec2 toVertex = normalize(vertexCCOO.xy/vertexCCOO.w - posFocusCCOO.xy/posFocusCCOO.w);

                float cosAlpha = dot(dirFocus, toVertex);

                // Si el punt està dins del con del focus
                float beta = 0.0;

                if (cosAngleMax < cosAlpha) {

                    beta = (cosAlpha - cosAngleMax) / (1.0 - cosAngleMax);
                }

                fcolor += beta * colFocusSubmari[i];
            }
        }
    }

    float factor = smoothstep(-15.0, -8.0, vertexSCO.z);
    fcolor = mix(vec3(0,0,0), fcolor, factor);

    if ( pintaSubmari2Cop == true ){

        FragColor = vec4(fcolor,0.7);
    } else if ( pintaPrisma == true ) {

        fcolor = mix(vec3(1,1,1), fcolor, noise(vec2(Vertex.x*0.25,Vertex.y*0.25)));
        FragColor = vec4(fcolor,0.2);
    } else {

        FragColor = vec4(fcolor,1);
    }
}
