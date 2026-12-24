#include <obs-module.h>
#include <graphics/vec2.h>
#include <graphics/vec4.h>
#include <util/platform.h>

#include <cmath>
#include <stdio.h>

#include "patterns-source.hpp"
#include "background.hpp"
#include "mixer.hpp"
#include "shapes.hpp"
#include "textures.hpp"
#include "audio-reactive.hpp"
#include "presets.hpp"

#define PATTERNS_CX 320
#define PATTERNS_CY 180

static const char *pattern_effect = R"(
uniform float4x4 ViewProj;
uniform float2 resolution;
uniform float4 shape_color;
uniform float4 bg_color;
uniform float density;
/* Categoría 3 — REJILLA activa (GridType sincronizado
   con general.hpp): 0 cuadrada · 1 escalonada ·
   2 hexagonal · 3 rombo · 4 polar · 5 aleatoria */
uniform float grid_type;
/* Categoría 3 — SIMETRÍA/ESPEJO (MirrorAxis sincronizado
   con general.hpp): 0 sin espejo · 1 izquierda-derecha ·
   2 arriba-abajo · 3 ambos; mirror_count = reflejos por eje
   (1..16; con "Ambas" = N×N copias) */
uniform float mirror_axis;
uniform float mirror_count;
uniform float size;
uniform float paint_bg;
/* Categoría 2 — opacidad PROPIA del fondo (0..1; el
   fondo se compone bajo las formas con su alfa) */
uniform float bg_opacity;
uniform float shape_type;
uniform float polygon_sides;
uniform float angle;
uniform float edge_smooth;
/* Viñeta (Mezclador, Fase 6): 0..1 — transparencia
   radial que atenúa SÓLO las formas hacia las esquinas */
uniform float vignette;
uniform float2 scroll;
/* FIX parpadeo del desplazamiento: sesgos del
   envoltorio por celda (los calcula el CPU en el
   render). gid_bias = períodos ya envueltos en el
   espacio de rejilla → el id de celda viaja con el
   patrón (mezcla/variaciones/visibilidad/centelleo/
   tono no se re-sortean en el salto). grain_bias =
   scroll_envuelto − scroll_crudo en px → el grano
   se evalúa en el coord sin envolver. */
uniform float2 gid_bias;
uniform float2 grain_bias;
uniform float pulse;
/* Fase 4 — variación (variation.hpp) y mezcla de 2 */
uniform float shape2_type;
uniform float mix_amount;
uniform float vis_mode;
uniform float vis_amount;
uniform float vis_speed;
uniform float twinkle;
uniform float twinkle_speed;
uniform float size_var;
uniform float rot_var;
uniform float hue_var;
uniform float time;
/* Fase 5 → Paso B — texturas POR RANURA: textura, flag y
   tamaño de cada ranura (tex/tex2..tex8 — patrón shape*:
   ranura 1 sin número). El shader muestrea la de SU slot. */
uniform texture2d tex;
uniform texture2d tex2;
uniform texture2d tex3;
uniform texture2d tex4;
uniform texture2d tex5;
uniform texture2d tex6;
uniform texture2d tex7;
uniform texture2d tex8;
uniform float tex_ok;
uniform float tex_ok2;
uniform float tex_ok3;
uniform float tex_ok4;
uniform float tex_ok5;
uniform float tex_ok6;
uniform float tex_ok7;
uniform float tex_ok8;
uniform float2 tex_size;
uniform float2 tex_size2;
uniform float2 tex_size3;
uniform float2 tex_size4;
uniform float2 tex_size5;
uniform float2 tex_size6;
uniform float2 tex_size7;
uniform float2 tex_size8;
/* Fase 6 — N formas: nº activas (2..8) y tipos 3..8
   (los tipos 1 y 2 van en shape_type / shape2_type) */
uniform float shape_count;
uniform float shape3_type;
uniform float shape4_type;
uniform float shape5_type;
uniform float shape6_type;
uniform float shape7_type;
uniform float shape8_type;
/* Paso A — valores POR RANURA (color/tamaño/ángulo de las
   formas 2..8; la ranura 1 usa los uniforms base shape_color,
   size y angle — mismo patrón que shape2_type) */
uniform float4 shape_color2;
uniform float4 shape_color3;
uniform float4 shape_color4;
uniform float4 shape_color5;
uniform float4 shape_color6;
uniform float4 shape_color7;
uniform float4 shape_color8;
uniform float size2;
uniform float size3;
uniform float size4;
uniform float size5;
uniform float size6;
uniform float size7;
uniform float size8;
uniform float angle2;
uniform float angle3;
uniform float angle4;
uniform float angle5;
uniform float angle6;
uniform float angle7;
uniform float angle8;
/* Paso B — extras por ranura 2..8 (la ranura 1 usa los
   uniforms base: suavidad, pulso, lados y variación) */
uniform float edge_smooth2;
uniform float edge_smooth3;
uniform float edge_smooth4;
uniform float edge_smooth5;
uniform float edge_smooth6;
uniform float edge_smooth7;
uniform float edge_smooth8;
uniform float pulse2;
uniform float pulse3;
uniform float pulse4;
uniform float pulse5;
uniform float pulse6;
uniform float pulse7;
uniform float pulse8;
/* Categoría 2 — DESPLAZAMIENTO POR FORMA (13/12/2026):
   modo/cantidad/frecuencia por ranura (patrón shape*:
   ranura 1 sin número). El desplazamiento es en el espacio
   LOCAL de la celda; cantidad = % del espacio libre. */
uniform float disp_mode;
uniform float disp_mode2;
uniform float disp_mode3;
uniform float disp_mode4;
uniform float disp_mode5;
uniform float disp_mode6;
uniform float disp_mode7;
uniform float disp_mode8;
uniform float disp_amt;
uniform float disp_amt2;
uniform float disp_amt3;
uniform float disp_amt4;
uniform float disp_amt5;
uniform float disp_amt6;
uniform float disp_amt7;
uniform float disp_amt8;
uniform float disp_freq;
uniform float disp_freq2;
uniform float disp_freq3;
uniform float disp_freq4;
uniform float disp_freq5;
uniform float disp_freq6;
uniform float disp_freq7;
uniform float disp_freq8;
uniform float polygon_sides2;
uniform float polygon_sides3;
uniform float polygon_sides4;
uniform float polygon_sides5;
uniform float polygon_sides6;
uniform float polygon_sides7;
uniform float polygon_sides8;
uniform float vis_mode2;
uniform float vis_mode3;
uniform float vis_mode4;
uniform float vis_mode5;
uniform float vis_mode6;
uniform float vis_mode7;
uniform float vis_mode8;
uniform float vis_amount2;
uniform float vis_amount3;
uniform float vis_amount4;
uniform float vis_amount5;
uniform float vis_amount6;
uniform float vis_amount7;
uniform float vis_amount8;
uniform float vis_speed2;
uniform float vis_speed3;
uniform float vis_speed4;
uniform float vis_speed5;
uniform float vis_speed6;
uniform float vis_speed7;
uniform float vis_speed8;
uniform float twinkle2;
uniform float twinkle3;
uniform float twinkle4;
uniform float twinkle5;
uniform float twinkle6;
uniform float twinkle7;
uniform float twinkle8;
uniform float twinkle_speed2;
uniform float twinkle_speed3;
uniform float twinkle_speed4;
uniform float twinkle_speed5;
uniform float twinkle_speed6;
uniform float twinkle_speed7;
uniform float twinkle_speed8;
uniform float size_var2;
uniform float size_var3;
uniform float size_var4;
uniform float size_var5;
uniform float size_var6;
uniform float size_var7;
uniform float size_var8;
uniform float rot_var2;
uniform float rot_var3;
uniform float rot_var4;
uniform float rot_var5;
uniform float rot_var6;
uniform float rot_var7;
uniform float rot_var8;
uniform float hue_var2;
uniform float hue_var3;
uniform float hue_var4;
uniform float hue_var5;
uniform float hue_var6;
uniform float hue_var7;
uniform float hue_var8;
/* Categoría 4 — grosor del contorno POR RANURA en
   % del radio (0..1 desde CPU; 0 = sin contorno,
   1.0 = el contorno cubre toda la forma) — ranura 1
   sin número */
uniform float stroke;
uniform float stroke2;
uniform float stroke3;
uniform float stroke4;
uniform float stroke5;
uniform float stroke6;
uniform float stroke7;
uniform float stroke8;
/* Categoría 2 — OPACIDAD: general (maestro de TODA la
   salida) y POR RANURA (0..1 desde CPU; 1 = opaca;
   ranura 1 sin número) */
uniform float global_opacity;
uniform float opacity;
uniform float opacity2;
uniform float opacity3;
uniform float opacity4;
uniform float opacity5;
uniform float opacity6;
uniform float opacity7;
uniform float opacity8;
/* Categoría 4 — PINTURAS INDEPENDIENTES por ranura: color y
   opacidad del CONTORNO, y degradados de relleno/contorno
   (checkbox → color + TIPO 0 lineal · 1 radial · 2
   diamante + INVERTIR + DIRECCIÓN en grados). Ranura 1
   sin número. */
uniform float4 stroke_color;
uniform float4 stroke_color2;
uniform float4 stroke_color3;
uniform float4 stroke_color4;
uniform float4 stroke_color5;
uniform float4 stroke_color6;
uniform float4 stroke_color7;
uniform float4 stroke_color8;
uniform float stroke_opacity;
uniform float stroke_opacity2;
uniform float stroke_opacity3;
uniform float stroke_opacity4;
uniform float stroke_opacity5;
uniform float stroke_opacity6;
uniform float stroke_opacity7;
uniform float stroke_opacity8;
uniform float fill_grad;
uniform float fill_grad2;
uniform float fill_grad3;
uniform float fill_grad4;
uniform float fill_grad5;
uniform float fill_grad6;
uniform float fill_grad7;
uniform float fill_grad8;
uniform float4 fill_grad_color;
uniform float4 fill_grad_color2;
uniform float4 fill_grad_color3;
uniform float4 fill_grad_color4;
uniform float4 fill_grad_color5;
uniform float4 fill_grad_color6;
uniform float4 fill_grad_color7;
uniform float4 fill_grad_color8;
uniform float stroke_grad;
uniform float stroke_grad2;
uniform float stroke_grad3;
uniform float stroke_grad4;
uniform float stroke_grad5;
uniform float stroke_grad6;
uniform float stroke_grad7;
uniform float stroke_grad8;
uniform float4 stroke_grad_color;
uniform float4 stroke_grad_color2;
uniform float4 stroke_grad_color3;
uniform float4 stroke_grad_color4;
uniform float4 stroke_grad_color5;
uniform float4 stroke_grad_color6;
uniform float4 stroke_grad_color7;
uniform float4 stroke_grad_color8;
/* Degradado (pulido 13/12/2026): TIPO (0 lineal · 1 radial ·
   2 diamante), INVERTIR (1 = colores al revés) y DIRECCIÓN
   en grados (0° = eje de siempre) por pintura y ranura —
   relleno y contorno aparte. Ranura 1 sin número. */
uniform float fill_grad_type;
uniform float fill_grad_type2;
uniform float fill_grad_type3;
uniform float fill_grad_type4;
uniform float fill_grad_type5;
uniform float fill_grad_type6;
uniform float fill_grad_type7;
uniform float fill_grad_type8;
uniform float fill_grad_invert;
uniform float fill_grad_invert2;
uniform float fill_grad_invert3;
uniform float fill_grad_invert4;
uniform float fill_grad_invert5;
uniform float fill_grad_invert6;
uniform float fill_grad_invert7;
uniform float fill_grad_invert8;
uniform float fill_grad_dir;
uniform float fill_grad_dir2;
uniform float fill_grad_dir3;
uniform float fill_grad_dir4;
uniform float fill_grad_dir5;
uniform float fill_grad_dir6;
uniform float fill_grad_dir7;
uniform float fill_grad_dir8;
uniform float stroke_grad_type;
uniform float stroke_grad_type2;
uniform float stroke_grad_type3;
uniform float stroke_grad_type4;
uniform float stroke_grad_type5;
uniform float stroke_grad_type6;
uniform float stroke_grad_type7;
uniform float stroke_grad_type8;
uniform float stroke_grad_invert;
uniform float stroke_grad_invert2;
uniform float stroke_grad_invert3;
uniform float stroke_grad_invert4;
uniform float stroke_grad_invert5;
uniform float stroke_grad_invert6;
uniform float stroke_grad_invert7;
uniform float stroke_grad_invert8;
uniform float stroke_grad_dir;
uniform float stroke_grad_dir2;
uniform float stroke_grad_dir3;
uniform float stroke_grad_dir4;
uniform float stroke_grad_dir5;
uniform float stroke_grad_dir6;
uniform float stroke_grad_dir7;
uniform float stroke_grad_dir8;
/* GRANO del relleno por ranura (Categoría 4): cantidad
   0..1 (desde %·0.01 en CPU) y tamaño de partícula en px */
uniform float grain;
uniform float grain2;
uniform float grain3;
uniform float grain4;
uniform float grain5;
uniform float grain6;
uniform float grain7;
uniform float grain8;
uniform float grain_scale;
uniform float grain_scale2;
uniform float grain_scale3;
uniform float grain_scale4;
uniform float grain_scale5;
uniform float grain_scale6;
uniform float grain_scale7;
uniform float grain_scale8;
/* Categoría 4 — ACABADO por ranura (13/12/2026): BRILLO/NEON
   (glow 0..1 desde CPU), SOMBRA (opacidad 0..1, desplazamiento
   en px y color) y TEXTURA DE RELLENO (2º canal: imagen sobre
   el relleno de cualquier forma — flag y tamaño en px). Ranura
   1 sin número (glow/glow2.., shadow/shadow2.., …). */
uniform float glow;
uniform float glow2;
uniform float glow3;
uniform float glow4;
uniform float glow5;
uniform float glow6;
uniform float glow7;
uniform float glow8;
uniform float4 glow_color;
uniform float4 glow_color2;
uniform float4 glow_color3;
uniform float4 glow_color4;
uniform float4 glow_color5;
uniform float4 glow_color6;
uniform float4 glow_color7;
uniform float4 glow_color8;
uniform float shadow;
uniform float shadow2;
uniform float shadow3;
uniform float shadow4;
uniform float shadow5;
uniform float shadow6;
uniform float shadow7;
uniform float shadow8;
/* Sombra (pulido13/12/2026): ángulo de la LUZ en grados
   (0° = luz arriba, gira en sentido horario → la sombra cae
   en dirección opuesta), distancia en px y desenfoque
   (tipo 0..4 = Ninguno/Lineal/Dual/Radial/Gaussiano + cantidad
   0..1) */
uniform float shadow_angle;
uniform float shadow_angle2;
uniform float shadow_angle3;
uniform float shadow_angle4;
uniform float shadow_angle5;
uniform float shadow_angle6;
uniform float shadow_angle7;
uniform float shadow_angle8;
uniform float shadow_dist;
uniform float shadow_dist2;
uniform float shadow_dist3;
uniform float shadow_dist4;
uniform float shadow_dist5;
uniform float shadow_dist6;
uniform float shadow_dist7;
uniform float shadow_dist8;
uniform float shadow_blur_type;
uniform float shadow_blur_type2;
uniform float shadow_blur_type3;
uniform float shadow_blur_type4;
uniform float shadow_blur_type5;
uniform float shadow_blur_type6;
uniform float shadow_blur_type7;
uniform float shadow_blur_type8;
uniform float shadow_blur;
uniform float shadow_blur2;
uniform float shadow_blur3;
uniform float shadow_blur4;
uniform float shadow_blur5;
uniform float shadow_blur6;
uniform float shadow_blur7;
uniform float shadow_blur8;
uniform float4 shadow_color;
uniform float4 shadow_color2;
uniform float4 shadow_color3;
uniform float4 shadow_color4;
uniform float4 shadow_color5;
uniform float4 shadow_color6;
uniform float4 shadow_color7;
uniform float4 shadow_color8;
uniform texture2d ftex;
uniform texture2d ftex2;
uniform texture2d ftex3;
uniform texture2d ftex4;
uniform texture2d ftex5;
uniform texture2d ftex6;
uniform texture2d ftex7;
uniform texture2d ftex8;
uniform float ftex_ok;
uniform float ftex_ok2;
uniform float ftex_ok3;
uniform float ftex_ok4;
uniform float ftex_ok5;
uniform float ftex_ok6;
uniform float ftex_ok7;
uniform float ftex_ok8;
uniform float2 ftex_size;
uniform float2 ftex_size2;
uniform float2 ftex_size3;
uniform float2 ftex_size4;
uniform float2 ftex_size5;
uniform float2 ftex_size6;
uniform float2 ftex_size7;
uniform float2 ftex_size8;

/* NOMBRE NO RESERVADO: "sampler" es palabra reservada de HLSL
   (FXC: error X3000 unexpected token 'sampler' → el efecto no
   se creaba y la fuente no pintaba nada; fix 18/12/2026) */
sampler_state ps_sampler {
    Filter   = Linear;
    AddressU = Clamp;
    AddressV = Clamp;
};

struct VertInOut {
    float4 pos : POSITION;
    float2 uv  : TEXCOORD0;
};

VertInOut VSDefault(VertInOut vert_in)
{
    VertInOut vert_out;
    vert_out.pos = mul(float4(vert_in.pos.xyz, 1.0), ViewProj);
    vert_out.uv  = vert_in.uv;
    return vert_out;
}

/* Caja con semiejes b (extremos a 0) */
float sdBox(float2 p, float2 b)
{
    float2 q = abs(p) - b;
    return length(max(q, float2(0.0, 0.0))) + min(max(q.x, q.y), 0.0);
}

/* Distancia al segmento a-b (con extremos) */
float sdSegment(float2 p, float2 a, float2 b)
{
    float2 pa = p - a;
    float2 ba = b - a;
    float h = clamp(dot(pa, ba) / dot(ba, ba), 0.0, 1.0);
    return length(pa - ba * h);
}

/* Rotación de v con cos/sin ya calculados */
float2 rot2(float2 v, float c, float s)
{
    return float2(v.x * c - v.y * s, v.x * s + v.y * c);
}

/* Polígono regular de n lados y radio rad, vértice
   arriba. Exacto: pliegue angular al sector del lado,
   distancia al segmento y signo por su semiplano. */
float sdNgon(float2 p, float n, float rad)
{
    p = float2(p.y, -p.x);
    float k = 6.2831853 / n;
    float a = atan2(p.y, p.x);
    a = abs(a - k * floor(a / k + 0.5));
    float2 q = float2(cos(a), sin(a)) * length(p);
    float2 v0 = float2(rad, 0.0);
    float2 vk = float2(cos(k), sin(k)) * rad;
    float d = sdSegment(q, v0, vk);
    float2 nrm = float2(cos(k * 0.5), sin(k * 0.5));
    float side = 2.0 * step(rad * cos(k * 0.5), dot(q, nrm)) - 1.0;
    return d * side;
}

/* Estrella de 5 puntas, rad = radio de las puntas;
   radio interior 0.382·rad (razón áurea) */
float sdStar(float2 p, float rad)
{
    p = float2(p.y, -p.x);
    float k = 1.2566371; /* 72 grados = 2*PI/5 */
    float a = atan2(p.y, p.x);
    a = abs(a - k * floor(a / k + 0.5));
    float2 q = float2(cos(a), sin(a)) * length(p);
    float2 va = float2(rad, 0.0);
    float2 vb = float2(0.309017, 0.224514) * rad;
    float d = sdSegment(q, va, vb);
    float2 e = vb - va;
    float2 nrm = float2(e.y, -e.x);
    float side = 2.0 * step(dot(va, nrm), dot(q, nrm)) - 1.0;
    return d * side;
}

/* Hash determinista por celda (Hoskins): sin senos →
   estable entre GPUs/backends; entrada pequeña (ids de
   celda) para máxima precisión del float */
float hash12(float2 p)
{
    float3 p3 = frac(float3(p.x, p.y, p.x) * 0.1031);
    float d = dot(p3, float3(p3.y, p3.z, p3.x) +
              float3(33.33, 33.33, 33.33));
    p3 = p3 + float3(d, d, d);
    return frac((p3.x + p3.y) * p3.z);
}

/* Rotación de tono alrededor del eje gris (Rodrigues);
   turns = vueltas completas 0..1 (hue_var desde CPU) */
float3 hue_rotate(float3 col, float turns)
{
    float a = turns * 6.2831853;
    float ca = cos(a);
    float sa = sin(a);
    float3 k = float3(0.57735027, 0.57735027, 0.57735027);
    float3 kv = float3(col.y * k.z - col.z * k.y,
                      col.z * k.x - col.x * k.z,
                      col.x * k.y - col.y * k.x);
    return col * ca + kv * sa + k * (dot(k, col) * (1.0 - ca));
}

/* DEGRADADO (pulido 13/12/2026): parámetro 0..1 de ESTA
   pintura según su TIPO: 0 lineal (proyección sobre el eje
   base girado DIR grados en SENTIDO HORARIO — 0° = el eje
   de siempre, idéntico al aspecto anterior), 1 radial (del
   centro hacia fuera) y 2 diamante (Manhattan sobre coords
   giradas por DIR). INV 1 = colores al revés. loc = coords
   locales (giran con la forma); rad = medio tamaño (eje y
   escala del lineal; escala de radial/diamante en
   formas/textura); ext = escala de radial/diamante en
   LÍNEAS (0.5 = media celda — con el espesor rad quedaría
   un punto minúsculo); axis = eje base del lineal: (0,1)
   en formas/textura (arriba→abajo) y perpendicular a la
   línea (y en horizontal, x en vertical). */
float grad_t(float2 loc, float rad, float ext, float typ,
         float dir, float inv, float2 axis)
{
    float gt;
    if (typ < 0.5) {
        float a = dir * 0.0174532925;
        float2 n = rot2(axis, cos(a), sin(a));
        gt = saturate(0.5 + 0.5 * dot(loc, n) /
              max(rad, 0.0001));
    } else if (typ < 1.5) {
        gt = saturate(length(loc) / max(ext, 0.0001));
    } else {
        float a = dir * 0.0174532925;
        float2 lr = rot2(loc, cos(a), -sin(a));
        gt = saturate((abs(lr.x) + abs(lr.y)) /
              max(ext, 0.0001));
    }
    if (inv > 0.5)
        gt = 1.0 - gt;
    return gt;
}

/* ── REJILLAS ALTERNATIVAS (Categoría 3) ──────────
   Nº de sectores angulares de la rejilla polar: el arco
   en el radio de REFERENCIA (media diagonal del lienzo)
   ≈ 1 celda → sectores del mismo tamaño que las celdas
   de las demás rejillas. Mínimo 8. */
float polar_sectors(float cellv)
{
    float rref = 0.5 * length(resolution);
    float n = floor(6.2831853 * rref / max(cellv, 1.0) + 0.5);
    return max(n, 8.0);
}

/* Mapeo continuo px → coords de celda (frac = dentro de
   la celda; floor = id). grid_type:
     0 cuadrada · 1 escalonada (filas desfasadas ½) ·
     2 hexagonal (además paso Y √3/2·celda) ·
     3 rombo (rejilla girada 45°) ·
     4 polar (anillos + sectores; el scroll se
       REINTERPRETA: X gira el patrón, Y lo mueve en
       radio, ambos con período = celda → el envoltorio
       de la CPU sigue siendo exacto) ·
     5 aleatoria (misma celda cuadrada; el jitter se
       aplica aparte en el local, con gid fijo). */
float2 grid_map(float2 p, float cellv)
{
    if (grid_type < 0.5 || grid_type > 4.5)
        return p / cellv;
    if (grid_type < 1.5) {
        float row = floor(p.y / cellv);
        return float2(p.x / cellv +
                  0.5 * (row - 2.0 * floor(row * 0.5)),
                  p.y / cellv);
    }
    if (grid_type < 2.5) {
        float hy = cellv * 0.8660254; /* √3/2 */
        float row = floor(p.y / hy);
        return float2(p.x / cellv +
                  0.5 * (row - 2.0 * floor(row * 0.5)),
                  p.y / hy);
    }
    if (grid_type < 3.5)
        return rot2(p, 0.70710678, 0.70710678) / cellv;
    /* Polar: r = radio − scroll.Y (anillos hacia fuera) y
       ángulo − scroll.X·Δα/celda (giro); mismos signos que
       px = pantalla − scroll → los sesgos CPU con la
       fórmula clásica valen (con el intercambio de ejes
       que hace wrap_scroll). */
    float2 scr = p + scroll;
    float da = 6.2831853 / polar_sectors(cellv);
    float r = length(scr) - scroll.y;
    float a = atan2(scr.y, scr.x) - scroll.x * da / cellv;
    return float2(r / cellv, a / da);
}

/* Offset del píxel respecto al CENTRO de su celda, en
   unidades de celda (para la SDF). hex: el paso Y es hy →
   se reconvierte; polar: tangencial medido en el radio
   del centro del anillo (constante en toda la celda → la
   forma no se deforma con el radio). */
float2 grid_local(float2 p, float cellv)
{
    float2 o = frac(grid_map(p, cellv)) - 0.5;
    if (grid_type > 1.5 && grid_type < 2.5)
        o.y *= 0.8660254;
    else if (grid_type > 3.5 && grid_type < 4.5) {
        float2 scr = p + scroll;
        float ring = floor((length(scr) - scroll.y) / cellv);
        float rho = max((ring + 0.5) * cellv + scroll.y, 0.0);
        o.y *= 6.2831853 * rho /
               (polar_sectors(cellv) * cellv);
    }
    return o;
}

/* SIMETRÍA/ESPEJO (Categoría 3): pliega un eje normalizado
   (0..1) en N segmentos alternando espejo — la base es el
   PRIMER segmento y cada vecino lo refleja; las costuras
   quedan continuas y el patrón se repite/refleja N veces
   (N = 1 identidad; N = 2 clásico espejo). Paridad con
   floor (sin fmod) para el parser GLSL. */
float fold_mirror(float u, float n)
{
    float x = u * n;
    float k = floor(x);
    float f = x - k;
    float par = k - 2.0 * floor(k * 0.5);
    if (par >= 1.0)
        f = 1.0 - f;
    return f / n;
}

/* ── ACABADO (Categoría 4) — muestreo por ranura ──────
   El shader elige la textura de SU ranura con la misma
   cascada if del resto de valores (patrón shape*: ranura 1
   sin número). El guardado de UV es OBLIGATORIO: el sampler
   es Clamp y sin él la sombra/brillo se derramarían por
   toda la pantalla. Las funciones con parámetro textura
   evitan repetir la cadena de 8 en cada muestra. */
float4 tex_rgba(texture2d t, float2 uv)
{
    if (uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0 || uv.y > 1.0)
        return float4(0.0, 0.0, 0.0, 0.0);
    return t.Sample(ps_sampler, uv);
}

/* Textura PRINCIPAL de la forma de ESA ranura (imagen/fuente):
   la usan la sombra y el brillo de las ramas Imagen/Fuente */
float4 shape_rgba(float slot, float2 uv)
{
    if (slot < 0.5) return tex_rgba(tex, uv);
    if (slot < 1.5) return tex_rgba(tex2, uv);
    if (slot < 2.5) return tex_rgba(tex3, uv);
    if (slot < 3.5) return tex_rgba(tex4, uv);
    if (slot < 4.5) return tex_rgba(tex5, uv);
    if (slot < 5.5) return tex_rgba(tex6, uv);
    if (slot < 6.5) return tex_rgba(tex7, uv);
    return tex_rgba(tex8, uv);
}

/* Textura de RELLENO (2º canal) de ESA ranura */
float4 fill_rgba(float slot, float2 uv)
{
    if (slot < 0.5) return tex_rgba(ftex, uv);
    if (slot < 1.5) return tex_rgba(ftex2, uv);
    if (slot < 2.5) return tex_rgba(ftex3, uv);
    if (slot < 3.5) return tex_rgba(ftex4, uv);
    if (slot < 4.5) return tex_rgba(ftex5, uv);
    if (slot < 5.5) return tex_rgba(ftex6, uv);
    if (slot < 6.5) return tex_rgba(ftex7, uv);
    return tex_rgba(ftex8, uv);
}

/* BRILLO/NEON de las ramas Imagen/Fuente (sin SDF): el alfa
   de la textura de la forma se DILATA en 4 anillos × 8
   direcciones. Cada anillo ilumina todo lo que queda a menos
   de su radio del contenido (su muestra cae dentro) → halo
   que rodea el recorte con caída escalonada por pesos. ruv =
   radio completo en UV (misma escala de caja que uv). */
float glow_dilate(float slot, float2 uv, float2 ruv)
{
    float a = 0.0;
    float2 r;
    float2 q8 = float2(0.7071068, 0.7071068);

    /* Anillo 1 — 30 % del radio, peso 1.00 */
    r = ruv * 0.30;
    a = max(a, shape_rgba(slot, uv + float2(r.x, 0.0)).a);
    a = max(a, shape_rgba(slot, uv - float2(r.x, 0.0)).a);
    a = max(a, shape_rgba(slot, uv + float2(0.0, r.y)).a);
    a = max(a, shape_rgba(slot, uv - float2(0.0, r.y)).a);
    a = max(a, shape_rgba(slot, uv + q8 * r).a);
    a = max(a, shape_rgba(slot, uv - q8 * r).a);
    a = max(a, shape_rgba(slot, uv + float2(q8.x, -q8.y) * r).a);
    a = max(a, shape_rgba(slot, uv + float2(-q8.x, q8.y) * r).a);

    /* Anillo 2 — 55 %, peso 0.72 */
    r = ruv * 0.55;
    a = max(a, 0.72 * shape_rgba(slot, uv + float2(r.x, 0.0)).a);
    a = max(a, 0.72 * shape_rgba(slot, uv - float2(r.x, 0.0)).a);
    a = max(a, 0.72 * shape_rgba(slot, uv + float2(0.0, r.y)).a);
    a = max(a, 0.72 * shape_rgba(slot, uv - float2(0.0, r.y)).a);
    a = max(a, 0.72 * shape_rgba(slot, uv + q8 * r).a);
    a = max(a, 0.72 * shape_rgba(slot, uv - q8 * r).a);
    a = max(a, 0.72 * shape_rgba(slot, uv + float2(q8.x, -q8.y) * r).a);
    a = max(a, 0.72 * shape_rgba(slot, uv + float2(-q8.x, q8.y) * r).a);

    /* Anillo 3 — 78 %, peso 0.48 */
    r = ruv * 0.78;
    a = max(a, 0.48 * shape_rgba(slot, uv + float2(r.x, 0.0)).a);
    a = max(a, 0.48 * shape_rgba(slot, uv - float2(r.x, 0.0)).a);
    a = max(a, 0.48 * shape_rgba(slot, uv + float2(0.0, r.y)).a);
    a = max(a, 0.48 * shape_rgba(slot, uv - float2(0.0, r.y)).a);
    a = max(a, 0.48 * shape_rgba(slot, uv + q8 * r).a);
    a = max(a, 0.48 * shape_rgba(slot, uv - q8 * r).a);
    a = max(a, 0.48 * shape_rgba(slot, uv + float2(q8.x, -q8.y) * r).a);
    a = max(a, 0.48 * shape_rgba(slot, uv + float2(-q8.x, q8.y) * r).a);

    /* Anillo 4 — 100 %, peso 0.26 */
    r = ruv;
    a = max(a, 0.26 * shape_rgba(slot, uv + float2(r.x, 0.0)).a);
    a = max(a, 0.26 * shape_rgba(slot, uv - float2(r.x, 0.0)).a);
    a = max(a, 0.26 * shape_rgba(slot, uv + float2(0.0, r.y)).a);
    a = max(a, 0.26 * shape_rgba(slot, uv - float2(0.0, r.y)).a);
    a = max(a, 0.26 * shape_rgba(slot, uv + q8 * r).a);
    a = max(a, 0.26 * shape_rgba(slot, uv - q8 * r).a);
    a = max(a, 0.26 * shape_rgba(slot, uv + float2(q8.x, -q8.y) * r).a);
    a = max(a, 0.26 * shape_rgba(slot, uv + float2(-q8.x, q8.y) * r).a);
    return a;
}

/* Cobertura de la SOMBRA con DESENFOQUE por tipo (pulido
   13/12/2026): dsh = distancia al borde de la silueta;
   sfe = feather + cantidad·radio (banda de caída); rad =
   radio de la forma; dc = distancia al centro/eje de la
   silueta (para Radial). typ 0 = Ninguno → la suavidad del
   borde de siempre (smoothstep con feather). */
float shadow_cov(float dsh, float feather, float sfe, float rad,
             float typ, float dc)
{
    if (typ < 0.5)
        return 1.0 - smoothstep(-feather, feather, dsh);
    /* base lineal: 1 dentro de la banda, 0.5 en el borde */
    float a = saturate((sfe - dsh) / (2.0 * sfe));
    if (typ < 1.5)
        return a; /* Lineal */
    if (typ < 2.5) {
        /* Dual: núcleo marcado + halo tenue por fuera */
        float b = saturate((sfe * 2.5 - dsh) / (5.0 * sfe));
        return max(a, 0.35 * b);
    }
    if (typ < 3.5) {
        /* Radial: la sombra se desvanece desde el centro de
           su silueta hacia fuera */
        float rr = rad + sfe;
        return a * saturate((rr - dc) / max(rr, 0.0001));
    }
    /* Gaussiano: caída con cola larga (0.5 en el borde) */
    return saturate((exp(-0.6931472 * (dsh + sfe) / sfe) - 0.02) *
            1.0204082);
}

/* Sombra de las ramas Imagen/Fuente con DESENFOQUE: la
   silueta (alfa) se promedia en 2 anillos × 8 direcciones
   (ruv = radio en UV) y los pesos por anillo dan la curva
   del tipo (1/3 y 3 = promedio parejo; 2 = Dual; 4 = con
   más peso al centro). Radial aplica además su factor
   radial en la rama. */
float tex_shadow_alpha(float slot, float2 uv, float2 ruv,
               float typ)
{
    float c = shape_rgba(slot, uv).a;
    float2 q8 = float2(0.7071068, 0.7071068);
    float2 r1 = ruv * 0.5;
    float i1 = 0.0;
    float i2 = 0.0;

    i1 += shape_rgba(slot, uv + float2(r1.x, 0.0)).a;
    i1 += shape_rgba(slot, uv - float2(r1.x, 0.0)).a;
    i1 += shape_rgba(slot, uv + float2(0.0, r1.y)).a;
    i1 += shape_rgba(slot, uv - float2(0.0, r1.y)).a;
    i1 += shape_rgba(slot, uv + q8 * r1).a;
    i1 += shape_rgba(slot, uv - q8 * r1).a;
    i1 += shape_rgba(slot, uv + float2(q8.x, -q8.y) * r1).a;
    i1 += shape_rgba(slot, uv + float2(-q8.x, q8.y) * r1).a;
    i1 *= 0.125;

    i2 += shape_rgba(slot, uv + float2(ruv.x, 0.0)).a;
    i2 += shape_rgba(slot, uv - float2(ruv.x, 0.0)).a;
    i2 += shape_rgba(slot, uv + float2(0.0, ruv.y)).a;
    i2 += shape_rgba(slot, uv - float2(0.0, ruv.y)).a;
    i2 += shape_rgba(slot, uv + q8 * ruv).a;
    i2 += shape_rgba(slot, uv - q8 * ruv).a;
    i2 += shape_rgba(slot, uv + float2(q8.x, -q8.y) * ruv).a;
    i2 += shape_rgba(slot, uv + float2(-q8.x, q8.y) * ruv).a;
    i2 *= 0.125;

    if (typ < 1.5)
        return (c + i1 + i2) * 0.33333334; /* Lineal */
    if (typ < 2.5)
        return max((c + i1) * 0.5, 0.4 * i2); /* Dual */
    if (typ < 3.5)
        return (c + i1 + i2) * 0.33333334; /* Radial (factor aparte) */
    return (c * 2.0 + i1 * 1.5 + i2 * 0.6) * 0.24331094; /* Gaussiano */
}

float4 PSPattern(VertInOut vert_in) : TARGET
{
    /* SIMETRÍA/ESPEJO (Categoría 3): el pliegue va en
       espacio de PANTALLA antes de restar el scroll → el
       eje del espejo queda fijo en pantalla y el contenido
       fluye reflejado (gid, mezcla, variaciones, texturas
       y grano se pliegan juntos → simetría perfecta). Con
       eje 0 el pliegue no se ejecuta (escenas intactas). */
    float2 sp = vert_in.uv;
    if (mirror_axis > 0.5) {
        float mn = max(mirror_count, 1.0);
        if (mirror_axis < 1.5 || mirror_axis > 2.5)
            sp.x = fold_mirror(sp.x, mn);
        if (mirror_axis > 1.5)
            sp.y = fold_mirror(sp.y, mn);
    }
    float2 px = sp * resolution - scroll;
    float cell = resolution.x / max(density, 1.0);
    float c = cos(angle);
    float s = sin(angle);

    /* Id de celda de la aleatoriedad POR FORMA (Fase 4):
       las líneas (ids 5.5..7.5 tras la renumeración del
       Diseño B) usan su rejilla girada (la misma de su
       SDF); el resto usa la rejilla ACTIVA (grid_type —
       Categoría 3). Custom image y OBS source siguen la
       rejilla activa. Se calcula con el ángulo BASE: la
       variación de rotación necesita ya el hash de esta
       celda y no puede aplicarse antes. */
    float lg = 0.0;
    float2 grid;
    if (shape_type >= 5.5 && shape_type <= 7.5) {
        lg = 1.0;
        grid = rot2(px, c, s) / cell;
    } else {
        grid = grid_map(px, cell);
    }
    float2 gid = floor(grid);
    /* SESGO DEL ENVOLTORIO (fix parpadeo): compensa los
       períodos ya envueltos en el scroll → el id de
       celda viaja CON el patrón (patrón "real"
       infinito) y el salto por celda no re-sortea
       mezcla/variaciones/visibilidad/centelleo/tono.
       En líneas el sesgo viene en el espacio girado. */
    gid += gid_bias;
    /* POLAR — id angular SIN COSTURA: en la rama de atan2
       el índice salta N sectores al cruzar ±π; el módulo N
       lo hace continuo y cada anillo queda con N ids
       únicos (el id viaja con el patrón igual). */
    if (lg < 0.5 && grid_type > 3.5 && grid_type < 4.5) {
        float pn = polar_sectors(cell);
        gid.y = gid.y - pn * floor(gid.y / pn);
    }

    /* MEZCLA (Fase 4/6): mix = % de celdas con una forma
       del grupo 2..N — cada celda tira la suerte una vez;
       un 2º dado elige la RANURA (reparto IGUALITARIO,
       pesos individuales pendientes; con N=2 siempre la
       ranura 1 → idéntico al comportamiento de la Fase 4).
       slot = ranura elegida (0 = forma 1) → indexa TODOS
       los valores individuales (Pasos A + B). */
    float st = shape_type;
    float slot = 0.0;
    if (mix_amount > 0.0) {
        if (hash12(gid + float2(71.7, 13.3)) < mix_amount) {
            float rr = hash12(gid + float2(19.4, 83.6));
            slot = floor(rr * max(shape_count - 1.0, 1.0)) + 1.0;
            st = shape2_type;
            if (slot > 1.5) st = shape3_type;
            if (slot > 2.5) st = shape4_type;
            if (slot > 3.5) st = shape5_type;
            if (slot > 4.5) st = shape6_type;
            if (slot > 5.5) st = shape7_type;
            if (slot > 6.5) st = shape8_type;
        }
    }

    /* VISIBILIDAD (Fase 4 + Paso B POR RANURA): hidden = 1 →
       la forma no se pinta. Estática: suerte fija por celda.
       Animada: cada celda entra/sale con fase propia. Los
       parámetros son los de ESTA ranura (sólo si su modo
       ≠ none). Se calcula DESPUÉS de la mezcla porque
       depende del slot elegido. */
    float vm = vis_mode;
    if (slot > 0.5) vm = vis_mode2;
    if (slot > 1.5) vm = vis_mode3;
    if (slot > 2.5) vm = vis_mode4;
    if (slot > 3.5) vm = vis_mode5;
    if (slot > 4.5) vm = vis_mode6;
    if (slot > 5.5) vm = vis_mode7;
    if (slot > 6.5) vm = vis_mode8;
    float va = vis_amount;
    if (slot > 0.5) va = vis_amount2;
    if (slot > 1.5) va = vis_amount3;
    if (slot > 2.5) va = vis_amount4;
    if (slot > 3.5) va = vis_amount5;
    if (slot > 4.5) va = vis_amount6;
    if (slot > 5.5) va = vis_amount7;
    if (slot > 6.5) va = vis_amount8;
    float vspeed = vis_speed;
    if (slot > 0.5) vspeed = vis_speed2;
    if (slot > 1.5) vspeed = vis_speed3;
    if (slot > 2.5) vspeed = vis_speed4;
    if (slot > 3.5) vspeed = vis_speed5;
    if (slot > 4.5) vspeed = vis_speed6;
    if (slot > 5.5) vspeed = vis_speed7;
    if (slot > 6.5) vspeed = vis_speed8;
    float hidden = 0.0;
    if (vm > 0.5 && va > 0.0) {
        if (vm < 1.5) {
            if (hash12(gid) < va)
                hidden = 1.0;
        } else {
            float phase = hash12(gid + float2(17.3, 41.9));
            if (frac(time * vspeed + phase) < va)
                hidden = 1.0;
        }
    }

    /* VARIACIONES por forma (Fase 4 + Paso B POR RANURA):
       tamaño ±svar (0..1, suelo 5% para no invertir la SDF) */
    float svar = size_var;
    if (slot > 0.5) svar = size_var2;
    if (slot > 1.5) svar = size_var3;
    if (slot > 2.5) svar = size_var4;
    if (slot > 3.5) svar = size_var5;
    if (slot > 4.5) svar = size_var6;
    if (slot > 5.5) svar = size_var7;
    if (slot > 6.5) svar = size_var8;
    float size_mul = 1.0;
    if (svar > 0.0) {
        float hz = hash12(gid + float2(5.55, 91.2));
        size_mul = 1.0 + (hz * 2.0 - 1.0) * svar;
        if (size_mul < 0.05)
            size_mul = 0.05;
    }

    /* VALORES POR RANURA (Paso A): tamaño, ángulo y color
       de la forma elegida en esta celda; la ranura 0 usa
       los uniforms base (size/angle/shape_color) */
    float sz = size;
    if (slot > 0.5) sz = size2;
    if (slot > 1.5) sz = size3;
    if (slot > 2.5) sz = size4;
    if (slot > 3.5) sz = size5;
    if (slot > 4.5) sz = size6;
    if (slot > 5.5) sz = size7;
    if (slot > 6.5) sz = size8;

    float ang = angle;
    if (slot > 0.5) ang = angle2;
    if (slot > 1.5) ang = angle3;
    if (slot > 2.5) ang = angle4;
    if (slot > 3.5) ang = angle5;
    if (slot > 4.5) ang = angle6;
    if (slot > 5.5) ang = angle7;
    if (slot > 6.5) ang = angle8;
    float rvar = rot_var;
    if (slot > 0.5) rvar = rot_var2;
    if (slot > 1.5) rvar = rot_var3;
    if (slot > 2.5) rvar = rot_var4;
    if (slot > 3.5) rvar = rot_var5;
    if (slot > 4.5) rvar = rot_var6;
    if (slot > 5.5) rvar = rot_var7;
    if (slot > 6.5) rvar = rot_var8;
    if (rvar > 0.0) {
        float hr = hash12(gid + float2(23.1, 67.9));
        ang = ang + (hr * 2.0 - 1.0) * rvar;
    }
    c = cos(ang);
    s = sin(ang);

    /* PULSO POR RANURA (Paso B): pv de ESTA forma (en el
       CPU se calcula amount·sin(2π·freq·t) por ranura) */
    float pv = pulse;
    if (slot > 0.5) pv = pulse2;
    if (slot > 1.5) pv = pulse3;
    if (slot > 2.5) pv = pulse4;
    if (slot > 3.5) pv = pulse5;
    if (slot > 4.5) pv = pulse6;
    if (slot > 5.5) pv = pulse7;
    if (slot > 6.5) pv = pulse8;

    /* sz viene en [0,1] (size%·0.01 desde CPU) → rad =
       sz·0.5 = size%/200 de celda = mitad del diámetro; pulso (-1..1)
       hace crecer/menguar la forma; size_mul aplica la
       variación aleatoria de tamaño */
    float rad = sz * 0.5 * size_mul * saturate(1.0 + pv);
    /* POLAR — AJUSTE AL SECTOR (Categoría 3): los sectores
       se estrechan hacia el centro → la forma se encoge
       hasta caber (arco en el centro del anillo ≥ tamaño).
       rho = radio del CENTRO del anillo en pantalla —
       constante en la celda y estable al envolver el scroll
       → sin deformación ni parpadeos. Las líneas siguen su
       propia rejilla: no se tocan. */
    if (grid_type > 3.5 && grid_type < 4.5 &&
        (st < 5.5 || st > 7.5)) {
        float2 scrf = px + scroll;
        float ringf = floor((length(scrf) - scroll.y) / cell);
        float rhof = max((ringf + 0.5) * cell + scroll.y, 0.0);
        rad *= min(1.0, 6.2831853 * rhof /
                 (polar_sectors(cell) * cell));
    }
    float cover;
    float4 scol = shape_color;
    if (slot > 0.5) scol = shape_color2;
    if (slot > 1.5) scol = shape_color3;
    if (slot > 2.5) scol = shape_color4;
    if (slot > 3.5) scol = shape_color5;
    if (slot > 4.5) scol = shape_color6;
    if (slot > 5.5) scol = shape_color7;
    if (slot > 6.5) scol = shape_color8;
    float3 fill = scol.rgb;
    /* ACABADO (Categoría 4): coberturas de SOMBRA y BRILLO
       (las rellena cada rama); el color del brillo llega en
       el cascade (glow_color) y el de la sombra en shcol */
    float sh_a = 0.0;
    float gl_a = 0.0;

    /* SUAVIDAD Y LADOS POR RANURA (Paso B): esm/sides de
       ESTA forma (los usan los branches de abajo) */
    float esm = edge_smooth;
    if (slot > 0.5) esm = edge_smooth2;
    if (slot > 1.5) esm = edge_smooth3;
    if (slot > 2.5) esm = edge_smooth4;
    if (slot > 3.5) esm = edge_smooth5;
    if (slot > 4.5) esm = edge_smooth6;
    if (slot > 5.5) esm = edge_smooth7;
    if (slot > 6.5) esm = edge_smooth8;
    float sides = polygon_sides;
    if (slot > 0.5) sides = polygon_sides2;
    if (slot > 1.5) sides = polygon_sides3;
    if (slot > 2.5) sides = polygon_sides4;
    if (slot > 3.5) sides = polygon_sides5;
    if (slot > 4.5) sides = polygon_sides6;
    if (slot > 5.5) sides = polygon_sides7;
    if (slot > 6.5) sides = polygon_sides8;

    /* GROSOR DEL CONTORNO POR RANURA (Categoría 4): stk de
       ESTA forma (fracción del radio; 0 = sin contorno) */
    float stk = stroke;
    if (slot > 0.5) stk = stroke2;
    if (slot > 1.5) stk = stroke3;
    if (slot > 2.5) stk = stroke4;
    if (slot > 3.5) stk = stroke5;
    if (slot > 4.5) stk = stroke6;
    if (slot > 5.5) stk = stroke7;
    if (slot > 6.5) stk = stroke8;

    /* OPACIDAD POR RANURA (Categoría 2): op de ESTA forma
       (0..1; 1 = opaca) — la opacidad de RELLENO; se aplica
       en la composición de cada rama abajo */
    float op = opacity;
    if (slot > 0.5) op = opacity2;
    if (slot > 1.5) op = opacity3;
    if (slot > 2.5) op = opacity4;
    if (slot > 3.5) op = opacity5;
    if (slot > 4.5) op = opacity6;
    if (slot > 5.5) op = opacity7;
    if (slot > 6.5) op = opacity8;

    /* PINTURAS INDEPENDIENTES (Categoría 4): color y
       opacidad del contorno de ESTA forma, y flags/colores
       de degradado de relleno y contorno */
    float3 stk_rgb = stroke_color.rgb;
    if (slot > 0.5) stk_rgb = stroke_color2.rgb;
    if (slot > 1.5) stk_rgb = stroke_color3.rgb;
    if (slot > 2.5) stk_rgb = stroke_color4.rgb;
    if (slot > 3.5) stk_rgb = stroke_color5.rgb;
    if (slot > 4.5) stk_rgb = stroke_color6.rgb;
    if (slot > 5.5) stk_rgb = stroke_color7.rgb;
    if (slot > 6.5) stk_rgb = stroke_color8.rgb;
    float sop = stroke_opacity;
    if (slot > 0.5) sop = stroke_opacity2;
    if (slot > 1.5) sop = stroke_opacity3;
    if (slot > 2.5) sop = stroke_opacity4;
    if (slot > 3.5) sop = stroke_opacity5;
    if (slot > 4.5) sop = stroke_opacity6;
    if (slot > 5.5) sop = stroke_opacity7;
    if (slot > 6.5) sop = stroke_opacity8;
    float fg = fill_grad;
    if (slot > 0.5) fg = fill_grad2;
    if (slot > 1.5) fg = fill_grad3;
    if (slot > 2.5) fg = fill_grad4;
    if (slot > 3.5) fg = fill_grad5;
    if (slot > 4.5) fg = fill_grad6;
    if (slot > 5.5) fg = fill_grad7;
    if (slot > 6.5) fg = fill_grad8;
    float3 fgc = fill_grad_color.rgb;
    if (slot > 0.5) fgc = fill_grad_color2.rgb;
    if (slot > 1.5) fgc = fill_grad_color3.rgb;
    if (slot > 2.5) fgc = fill_grad_color4.rgb;
    if (slot > 3.5) fgc = fill_grad_color5.rgb;
    if (slot > 4.5) fgc = fill_grad_color6.rgb;
    if (slot > 5.5) fgc = fill_grad_color7.rgb;
    if (slot > 6.5) fgc = fill_grad_color8.rgb;
    float sg = stroke_grad;
    if (slot > 0.5) sg = stroke_grad2;
    if (slot > 1.5) sg = stroke_grad3;
    if (slot > 2.5) sg = stroke_grad4;
    if (slot > 3.5) sg = stroke_grad5;
    if (slot > 4.5) sg = stroke_grad6;
    if (slot > 5.5) sg = stroke_grad7;
    if (slot > 6.5) sg = stroke_grad8;
    float3 sgc = stroke_grad_color.rgb;
    if (slot > 0.5) sgc = stroke_grad_color2.rgb;
    if (slot > 1.5) sgc = stroke_grad_color3.rgb;
    if (slot > 2.5) sgc = stroke_grad_color4.rgb;
    if (slot > 3.5) sgc = stroke_grad_color5.rgb;
    if (slot > 4.5) sgc = stroke_grad_color6.rgb;
    if (slot > 5.5) sgc = stroke_grad_color7.rgb;
    if (slot > 6.5) sgc = stroke_grad_color8.rgb;
    /* Degradado (pulido): TIPO, INVERTIR y DIRECCIÓN de
       ESTA pintura — relleno y contorno por separado */
    float fgt = fill_grad_type;
    if (slot > 0.5) fgt = fill_grad_type2;
    if (slot > 1.5) fgt = fill_grad_type3;
    if (slot > 2.5) fgt = fill_grad_type4;
    if (slot > 3.5) fgt = fill_grad_type5;
    if (slot > 4.5) fgt = fill_grad_type6;
    if (slot > 5.5) fgt = fill_grad_type7;
    if (slot > 6.5) fgt = fill_grad_type8;
    float fgi = fill_grad_invert;
    if (slot > 0.5) fgi = fill_grad_invert2;
    if (slot > 1.5) fgi = fill_grad_invert3;
    if (slot > 2.5) fgi = fill_grad_invert4;
    if (slot > 3.5) fgi = fill_grad_invert5;
    if (slot > 4.5) fgi = fill_grad_invert6;
    if (slot > 5.5) fgi = fill_grad_invert7;
    if (slot > 6.5) fgi = fill_grad_invert8;
    float fgd = fill_grad_dir;
    if (slot > 0.5) fgd = fill_grad_dir2;
    if (slot > 1.5) fgd = fill_grad_dir3;
    if (slot > 2.5) fgd = fill_grad_dir4;
    if (slot > 3.5) fgd = fill_grad_dir5;
    if (slot > 4.5) fgd = fill_grad_dir6;
    if (slot > 5.5) fgd = fill_grad_dir7;
    if (slot > 6.5) fgd = fill_grad_dir8;
    float sgt = stroke_grad_type;
    if (slot > 0.5) sgt = stroke_grad_type2;
    if (slot > 1.5) sgt = stroke_grad_type3;
    if (slot > 2.5) sgt = stroke_grad_type4;
    if (slot > 3.5) sgt = stroke_grad_type5;
    if (slot > 4.5) sgt = stroke_grad_type6;
    if (slot > 5.5) sgt = stroke_grad_type7;
    if (slot > 6.5) sgt = stroke_grad_type8;
    float sgi = stroke_grad_invert;
    if (slot > 0.5) sgi = stroke_grad_invert2;
    if (slot > 1.5) sgi = stroke_grad_invert3;
    if (slot > 2.5) sgi = stroke_grad_invert4;
    if (slot > 3.5) sgi = stroke_grad_invert5;
    if (slot > 4.5) sgi = stroke_grad_invert6;
    if (slot > 5.5) sgi = stroke_grad_invert7;
    if (slot > 6.5) sgi = stroke_grad_invert8;
    float sgd = stroke_grad_dir;
    if (slot > 0.5) sgd = stroke_grad_dir2;
    if (slot > 1.5) sgd = stroke_grad_dir3;
    if (slot > 2.5) sgd = stroke_grad_dir4;
    if (slot > 3.5) sgd = stroke_grad_dir5;
    if (slot > 4.5) sgd = stroke_grad_dir6;
    if (slot > 5.5) sgd = stroke_grad_dir7;
    if (slot > 6.5) sgd = stroke_grad_dir8;

    /* GRANO (Categoría 4): cantidad y tamaño de ESTA forma;
       gfac = factor de brillo del RELLENO con ruido por
       partícula en el espacio del patrón (viaja con el
       desplazamiento). 1 = sin grano. */
    float gr = grain;
    if (slot > 0.5) gr = grain2;
    if (slot > 1.5) gr = grain3;
    if (slot > 2.5) gr = grain4;
    if (slot > 3.5) gr = grain5;
    if (slot > 4.5) gr = grain6;
    if (slot > 5.5) gr = grain7;
    if (slot > 6.5) gr = grain8;
    float grs = grain_scale;
    if (slot > 0.5) grs = grain_scale2;
    if (slot > 1.5) grs = grain_scale3;
    if (slot > 2.5) grs = grain_scale4;
    if (slot > 3.5) grs = grain_scale5;
    if (slot > 4.5) grs = grain_scale6;
    if (slot > 5.5) grs = grain_scale7;
    if (slot > 6.5) grs = grain_scale8;
    float gfac = 1.0;
    if (gr > 0.0) {
        /* Celda de grano en el coord SIN envolver (px +
           grain_bias = pantalla − scroll crudo): el
           grano viaja con el patrón y no re-sortea al
           envolver. Sin envoltorio 4096: hash12 aguanta
           ids hasta ~8·10^6 (días de scroll continuo). */
        float2 gc = floor((px + grain_bias) / max(grs, 1.0));
        float gn = hash12(gc + float2(13.7, 71.3));
        gfac = 1.0 + (gn - 0.5) * gr;
    }

    /* ACABADO POR RANURA (Categoría 4): brillo (glow), sombra
       (opacidad + desplazamiento en px → celda + color) y
       textura de relleno (flag + tamaño en px) de ESTA forma.
       soff_l = desplazamiento de la sombra en el ESPACIO LOCAL
       (se compensa la rotación para que la sombra caiga en
       pantalla aunque la forma gire). fk = encaje de la caja
       de la textura de relleno (misma fórmula que la rama de
       textura). */
    float glo = glow;
    if (slot > 0.5) glo = glow2;
    if (slot > 1.5) glo = glow3;
    if (slot > 2.5) glo = glow4;
    if (slot > 3.5) glo = glow5;
    if (slot > 4.5) glo = glow6;
    if (slot > 5.5) glo = glow7;
    if (slot > 6.5) glo = glow8;
    float shop = shadow;
    if (slot > 0.5) shop = shadow2;
    if (slot > 1.5) shop = shadow3;
    if (slot > 2.5) shop = shadow4;
    if (slot > 3.5) shop = shadow5;
    if (slot > 4.5) shop = shadow6;
    if (slot > 5.5) shop = shadow7;
    if (slot > 6.5) shop = shadow8;
    float4 glowc = glow_color;
    if (slot > 0.5) glowc = glow_color2;
    if (slot > 1.5) glowc = glow_color3;
    if (slot > 2.5) glowc = glow_color4;
    if (slot > 3.5) glowc = glow_color5;
    if (slot > 4.5) glowc = glow_color6;
    if (slot > 5.5) glowc = glow_color7;
    if (slot > 6.5) glowc = glow_color8;
    float4 shcol = shadow_color;
    if (slot > 0.5) shcol = shadow_color2;
    if (slot > 1.5) shcol = shadow_color3;
    if (slot > 2.5) shcol = shadow_color4;
    if (slot > 3.5) shcol = shadow_color5;
    if (slot > 4.5) shcol = shadow_color6;
    if (slot > 5.5) shcol = shadow_color7;
    if (slot > 6.5) shcol = shadow_color8;
    float sang = shadow_angle;
    if (slot > 0.5) sang = shadow_angle2;
    if (slot > 1.5) sang = shadow_angle3;
    if (slot > 2.5) sang = shadow_angle4;
    if (slot > 3.5) sang = shadow_angle5;
    if (slot > 4.5) sang = shadow_angle6;
    if (slot > 5.5) sang = shadow_angle7;
    if (slot > 6.5) sang = shadow_angle8;
    float sdist = shadow_dist;
    if (slot > 0.5) sdist = shadow_dist2;
    if (slot > 1.5) sdist = shadow_dist3;
    if (slot > 2.5) sdist = shadow_dist4;
    if (slot > 3.5) sdist = shadow_dist5;
    if (slot > 4.5) sdist = shadow_dist6;
    if (slot > 5.5) sdist = shadow_dist7;
    if (slot > 6.5) sdist = shadow_dist8;
    float styp = shadow_blur_type;
    if (slot > 0.5) styp = shadow_blur_type2;
    if (slot > 1.5) styp = shadow_blur_type3;
    if (slot > 2.5) styp = shadow_blur_type4;
    if (slot > 3.5) styp = shadow_blur_type5;
    if (slot > 4.5) styp = shadow_blur_type6;
    if (slot > 5.5) styp = shadow_blur_type7;
    if (slot > 6.5) styp = shadow_blur_type8;
    float sbr = shadow_blur;
    if (slot > 0.5) sbr = shadow_blur2;
    if (slot > 1.5) sbr = shadow_blur3;
    if (slot > 2.5) sbr = shadow_blur4;
    if (slot > 3.5) sbr = shadow_blur5;
    if (slot > 4.5) sbr = shadow_blur6;
    if (slot > 5.5) sbr = shadow_blur7;
    if (slot > 6.5) sbr = shadow_blur8;
    float fok = ftex_ok;
    if (slot > 0.5) fok = ftex_ok2;
    if (slot > 1.5) fok = ftex_ok3;
    if (slot > 2.5) fok = ftex_ok4;
    if (slot > 3.5) fok = ftex_ok5;
    if (slot > 4.5) fok = ftex_ok6;
    if (slot > 5.5) fok = ftex_ok7;
    if (slot > 6.5) fok = ftex_ok8;
    float2 fsize = ftex_size;
    if (slot > 0.5) fsize = ftex_size2;
    if (slot > 1.5) fsize = ftex_size3;
    if (slot > 2.5) fsize = ftex_size4;
    if (slot > 3.5) fsize = ftex_size5;
    if (slot > 4.5) fsize = ftex_size6;
    if (slot > 5.5) fsize = ftex_size7;
    if (slot > 6.5) fsize = ftex_size8;
    /* Desplazamiento de la sombra: ÁNGULO DE LA LUZ (grados,
       0° = luz arriba en sentido horario) → la sombra cae en
       dirección OPUESTA; DISTANCIA en px → unidades de celda */
    float sangr = sang * 0.0174532925;
    float2 soff = (sdist / max(cell, 1.0)) *
              float2(-sin(sangr), cos(sangr));
    float2 soff_l = rot2(soff, c, -s);
    float faratio = fsize.x / max(fsize.y, 1.0);
    float2 fk = float2(max(1.0 / faratio, 1.0), max(faratio, 1.0));

    /* DESPLAZAMIENTO POR FORMA (Categoría 2 — 13/12/2026):
       modo/cantidad/frecuencia de ESTA ranura. El desplazamiento
       es en el ESPACIO LOCAL de la celda: la forma se mueve
       dentro de su celda (la rejilla y los ids no se tocan) y
       la cantidad es el % del espacio libre (0.5 - rad) para no
       salirse nunca de la celda. Las líneas (tramo continuo por
       celda) no se desplazan. dfade oculta el salto del
       envoltorio en la caída (la gota aparece arriba y sale
       abajo, como lluvia). */
    float dm = disp_mode;
    if (slot > 0.5) dm = disp_mode2;
    if (slot > 1.5) dm = disp_mode3;
    if (slot > 2.5) dm = disp_mode4;
    if (slot > 3.5) dm = disp_mode5;
    if (slot > 4.5) dm = disp_mode6;
    if (slot > 5.5) dm = disp_mode7;
    if (slot > 6.5) dm = disp_mode8;
    float da = disp_amt;
    if (slot > 0.5) da = disp_amt2;
    if (slot > 1.5) da = disp_amt3;
    if (slot > 2.5) da = disp_amt4;
    if (slot > 3.5) da = disp_amt5;
    if (slot > 4.5) da = disp_amt6;
    if (slot > 5.5) da = disp_amt7;
    if (slot > 6.5) da = disp_amt8;
    float df = disp_freq;
    if (slot > 0.5) df = disp_freq2;
    if (slot > 1.5) df = disp_freq3;
    if (slot > 2.5) df = disp_freq4;
    if (slot > 3.5) df = disp_freq5;
    if (slot > 4.5) df = disp_freq6;
    if (slot > 5.5) df = disp_freq7;
    if (slot > 6.5) df = disp_freq8;
    float2 doff = float2(0.0, 0.0);
    float dfade = 1.0;
    if (dm > 0.5 && da > 0.0 && rad > 0.0 &&
        (st < 5.5 || st > 7.5)) {
        float A = da * max(0.5 - rad, 0.0);
        if (dm < 1.5) {
            /* ORBITAL — gira alrededor del centro de la celda,
               fase distinta por celda (hash de gid) */
            float h = hash12(gid + float2(5.1, 29.3));
            float th = 6.2831853 * (df * time + h);
            doff = A * float2(cos(th), sin(th));
        } else if (dm < 2.5) {
            /* OLEAJE — onda viajera con fase por posición de
               celda (gid viaja con el patrón): el patrón
               "respira" en conjunto, no en líneas rectas */
            float th = 6.2831853 * df * time -
                       (gid.x + gid.y) * 0.7;
            doff = float2(A * 0.5 * sin(th + 1.0471976),
                          A * sin(th));
        } else if (dm < 3.5) {
            /* ALEATORIO — posición aleatoria por celda (pierde
               el aspecto de cuadrícula perfecta); con la
               frecuencia mínima queda prácticamente fijo */
            float h1 = hash12(gid + float2(61.7, 11.3));
            float h2 = hash12(gid + float2(23.9, 87.1));
            float th = 6.2831853 * df * time;
            doff = A * float2(sin(th + h1 * 6.2831853),
                              sin(th * 0.73 + h2 * 6.2831853));
        } else {
            /* CAÍDA/LLUVIA — gravedad dentro de la celda: fase
               por celda (gotas desfasadas), p² acelera hacia
               abajo y se envuelve; el fundido en los extremos
               oculta el salto del envoltorio */
            float h = hash12(gid + float2(47.3, 71.9));
            float p = frac(df * time + h);
            float gp = p * p;
            doff = float2(0.0, (gp - 0.5) * 2.0 * A);
            float w = 0.12 * saturate(da * 2.0);
            if (w > 0.001)
                dfade = smoothstep(0.0, w, p) *
                        (1.0 - smoothstep(1.0 - w, 1.0, p));
        }
    }
    /* hex: el paso vertical es hy → el desplazamiento en Y
       se mide en hy para no cruzar de fila (la paridad de
       la rejilla saltaría a mitad de movimiento) */
    float ycell = cell;
    if (grid_type > 1.5 && grid_type < 2.5)
        ycell = cell * 0.8660254;
    float2 pxd = px - float2(doff.x * cell, doff.y * ycell);

    /* REJILLA ALEATORIA (Categoría 3): jitter ESTÁTICO por
       celda — cada forma se desvía de su centro rompiendo
       la alineación, sin salirse de la celda (mismo
       espacio libre que el desplazamiento: 0.5 − rad − A, y
       el vector se normaliza para no excederlo en diagonal).
       Con gid fijo viaja con el patrón. Las líneas
       mantienen su rejilla. */
    float2 gjit = float2(0.0, 0.0);
    if (grid_type > 4.5 && (st < 5.5 || st > 7.5)) {
        float jm = max(0.5 - rad - da * max(0.5 - rad, 0.0),
                  0.0);
        if (jm > 0.0) {
            float2 rj = float2(hash12(gid + float2(7.7, 91.9)),
                       hash12(gid + float2(53.3, 17.1))) - 0.5;
            gjit = rj * (jm * 1.4142136);
        }
    }

    if (st > 7.5) {
        /* TEXTURA POR RANURA (Paso B): la textura de ESTA
           forma (imagen o fuente) ocupa la celda conservando
           su proporción; el alfa hace de cobertura y fuera
           no se pinta. Rota en el sitio como las formas. */
        float2 local = rot2(grid_local(pxd, cell) + gjit, c, s);
        float2 isize = tex_size;
        float iok = tex_ok;
        if (slot > 0.5) { isize = tex_size2; iok = tex_ok2; }
        if (slot > 1.5) { isize = tex_size3; iok = tex_ok3; }
        if (slot > 2.5) { isize = tex_size4; iok = tex_ok4; }
        if (slot > 3.5) { isize = tex_size5; iok = tex_ok5; }
        if (slot > 4.5) { isize = tex_size6; iok = tex_ok6; }
        if (slot > 5.5) { isize = tex_size7; iok = tex_ok7; }
        if (slot > 6.5) { isize = tex_size8; iok = tex_ok8; }
        float ar = isize.x / max(isize.y, 1.0);
        float2 k = float2(max(1.0 / ar, 1.0), max(ar, 1.0));
        float2 uv = 0.5 + local * k / max(2.0 * rad, 0.0001);
        float4 t = float4(0.0, 0.0, 0.0, 0.0);
        if (iok > 0.5 && uv.x >= 0.0 && uv.x <= 1.0 &&
            uv.y >= 0.0 && uv.y <= 1.0) {
            if (slot < 0.5) t = tex.Sample(ps_sampler, uv);
            else if (slot < 1.5) t = tex2.Sample(ps_sampler, uv);
            else if (slot < 2.5) t = tex3.Sample(ps_sampler, uv);
            else if (slot < 3.5) t = tex4.Sample(ps_sampler, uv);
            else if (slot < 4.5) t = tex5.Sample(ps_sampler, uv);
            else if (slot < 5.5) t = tex6.Sample(ps_sampler, uv);
            else if (slot < 6.5) t = tex7.Sample(ps_sampler, uv);
            else t = tex8.Sample(ps_sampler, uv);
        }
        fill = t.rgb;
        /* DEGRADADO de relleno también sobre la textura
           (Categoría 4): mismo motor por tipo/dirección */
        if (fg > 0.5) {
            float gt = grad_t(local, rad, rad, fgt, fgd,
                       fgi, float2(0.0, 1.0));
            fill = lerp(fill, fgc, gt);
        }
        /* GRANO también sobre el relleno-textura */
        fill *= gfac;
        /* Opacidad de relleno aplicada ya aquí (en texturas
           no hay contorno que componer) */
        cover = t.a * op;
        /* SOMBRA de la textura: la MISMA imagen desplazada en
           pantalla (silueta = su alfa); con desenfoque, la
           silueta se promedia en anillos (tex_shadow_alpha) */
        if (shop > 0.0) {
            float2 suv = uv - soff_l * k /
                     max(2.0 * rad, 0.0001);
            float fe = 1.0 / cell; /* sólo antialiasing */
            float sfe = fe + sbr * rad;
            float styp_eff = (sbr > 0.0) ? styp : 0.0;
            float acov;
            if (styp_eff < 0.5)
                acov = shape_rgba(slot, suv).a;
            else
                acov = tex_shadow_alpha(
                    slot, suv, sfe * k / max(2.0 * rad, 0.0001),
                    styp_eff);
            if (styp_eff > 2.5 && styp_eff < 3.5) {
                /* Radial: degradado desde el centro de la caja */
                float dc = length(local - soff_l);
                acov *= saturate((rad + sfe - dc) /
                         max(rad + sfe, 0.0001));
            }
            sh_a = acov * shop;
        }
        /* BRILLO/NEON: halo por DILATACIÓN del recorte de la
           imagen (ver glow_dilate); radio en celdas → UV */
        if (glo > 0.0) {
            float2 ruv = (glo * 0.5 * rad + 1.0 / cell) * k /
                     max(2.0 * rad, 0.0001);
            gl_a = glow_dilate(slot, uv, ruv) * glo;
        }
    } else if (st < 5.5) {
        /* Formas: giran en el sitio (la rejilla no).
           Ramas renumeradas (Diseño B, sin Anillo):
           Círculo <0.5, Cuadrado <1.5, Diamante <2.5,
           Cruz <3.5, Polígono <4.5, Estrella el resto */
        float2 local = rot2(grid_local(pxd, cell) + gjit, c, s);
        float d;

        if (st < 0.5)
            d = length(local) - rad;
        else if (st < 1.5)
            d = sdBox(local, float2(rad, rad));
        else if (st < 2.5)
            d = (abs(local.x) + abs(local.y) - rad) * 0.7071068;
        else if (st < 3.5) {
            float w = rad * 0.35;
            d = min(sdBox(local, float2(rad, w)),
                sdBox(local, float2(w, rad)));
        } else if (st < 4.5)
            d = sdNgon(local, max(sides, 3.0), rad);
        else
            d = sdStar(local, rad);

        float aa = 1.0 / cell;
        float feather = aa + esm * rad;

        /* DEGRADADO (Categoría 4): parámetro por TIPO
           (lineal/radial/diamante) con dirección e
           inversión en el espacio LOCAL de la forma (gira
           con ella); 0 = color base, 1 = color de
           degradado. Relleno y contorno POR SEPARADO */
        float gtf = grad_t(local, rad, rad, fgt, fgd,
                   fgi, float2(0.0, 1.0));
        float gts = grad_t(local, rad, rad, sgt, sgd,
                   sgi, float2(0.0, 1.0));
        float3 fpaint = fill;
        if (fg > 0.5)
            fpaint = lerp(fill, fgc, gtf);
        /* TEXTURA DE RELLENO (2º canal): la imagen se pinta
           SOBRE la pintura con su alfa (un PNG transparente
           deja ver el color/degradado de debajo); fuera de
           la caja de la imagen no toca el relleno */
        if (fok > 0.5) {
            float2 fuv = 0.5 + local /
                     max(2.0 * rad, 0.0001) * fk;
            float4 ft = fill_rgba(slot, fuv);
            fpaint = lerp(fpaint, ft.rgb, ft.a);
        }
        /* GRANO del relleno (el contorno queda limpio) */
        fpaint *= gfac;
        float3 spaint = stk_rgb;
        if (sg > 0.5)
            spaint = lerp(stk_rgb, sgc, gts);

        /* COBERTURAS: relleno = interior de la SDF;
           contorno = banda hacia DENTRO desde el borde
           (d = 0) hasta d = -tsw (tsw = grosor·radio),
           misma suavidad en los dos bordes. stk = 100 %
           → el contorno cubre toda la forma (con la fórmula
           de banda el centro quedaría a media opacidad) */
        float cf = 1.0 - smoothstep(-feather, feather, d);
        float cs = 0.0;
        if (stk > 0.999)
            cs = cf;
        else if (stk > 0.0) {
            float tsw = stk * rad;
            float s0 = smoothstep(-feather, feather, d);
            float s1 = smoothstep(-feather, feather, d + tsw);
            cs = saturate(s1 - s0);
        }

        /* COMPOSICIÓN contorno SOBRE relleno con opacidades
           INDEPENDIENTES (Categoría 4): el resultado sigue
           la cadena de siempre (centelleo, visibilidad,
           opacidad general…) más abajo */
        float ca = cs * sop;
        float fa = cf * op;
        float ov = ca + fa * (1.0 - ca);
        cover = ov;
        if (ov > 0.00001)
            fill = (spaint * ca + fpaint * fa * (1.0 - ca)) /
               ov;
        /* SOMBRA proyectada: la MISMA SDF evaluada con la
           forma desplazada en espacio de PANTALLA (soff_l);
           silueta completa (sin descomponer relleno/contorno);
           el desenfoque amplía la banda de caída según el
           tipo (shadow_cov) */
        if (shop > 0.0) {
            float2 sl = local - soff_l;
            float dsh;
            if (st < 0.5)
                dsh = length(sl) - rad;
            else if (st < 1.5)
                dsh = sdBox(sl, float2(rad, rad));
            else if (st < 2.5)
                dsh = (abs(sl.x) + abs(sl.y) - rad) * 0.7071068;
            else if (st < 3.5) {
                float w = rad * 0.35;
                dsh = min(sdBox(sl, float2(rad, w)),
                      sdBox(sl, float2(w, rad)));
            } else if (st < 4.5)
                dsh = sdNgon(sl, max(sides, 3.0), rad);
            else
                dsh = sdStar(sl, rad);
            float sfe = feather + sbr * rad;
            float styp_eff = (sbr > 0.0) ? styp : 0.0;
            sh_a = shop * shadow_cov(dsh, feather, sfe, rad,
                         styp_eff, length(sl));
        }
        /* BRILLO/NEON: halo por fuera del borde con caída
           cuadrática hasta glo·0.5·radio (+ antialiasing) */
        if (glo > 0.0) {
            float grr = glo * 0.5 * rad + aa;
            float gk = saturate(1.0 - d / grr);
            gl_a = glo * gk * gk;
        }
    } else {
        /* Líneas: rejilla girada → tramos continuos; mismas
           pinturas y composición relleno/contorno que las
           formas (Categoría 4). El lineal cruza el GROSOR
           de la línea (eje perpendicular = base; con
           dirección gira desde ahí); radial/diamante se
           normalizan a la CELDA (0.5). Relleno y contorno
           POR SEPARADO. */
        float2 local = frac(rot2(px, c, s) / cell) - 0.5;
        float d;

        if (st < 6.5)
            d = abs(local.y) - rad;
        else
            d = abs(local.x) - rad;

        float aa = 1.0 / cell;
        float feather = aa + esm * rad;

        float2 gaxis = float2(0.0, 1.0);
        if (st >= 6.5)
            gaxis = float2(1.0, 0.0);
        float gtf = grad_t(local, rad, 0.5, fgt, fgd, fgi,
                   gaxis);
        float gts = grad_t(local, rad, 0.5, sgt, sgd, sgi,
                   gaxis);
        float3 fpaint = fill;
        if (fg > 0.5)
            fpaint = lerp(fill, fgc, gtf);
        /* TEXTURA DE RELLENO (2º canal): la imagen se pinta
           SOBRE la pintura con su alfa; el encaje es por CELDA
           (local ∈ [-0.5,0.5]) y fuera de la caja no toca */
        if (fok > 0.5) {
            float2 fuv = 0.5 + local * fk;
            float4 ft = fill_rgba(slot, fuv);
            fpaint = lerp(fpaint, ft.rgb, ft.a);
        }
        /* GRANO del relleno (el contorno queda limpio) */
        fpaint *= gfac;
        float3 spaint = stk_rgb;
        if (sg > 0.5)
            spaint = lerp(stk_rgb, sgc, gts);

        float cf = 1.0 - smoothstep(-feather, feather, d);
        float cs = 0.0;
        if (stk > 0.999)
            cs = cf;
        else if (stk > 0.0) {
            float tsw = stk * rad;
            float s0 = smoothstep(-feather, feather, d);
            float s1 = smoothstep(-feather, feather, d + tsw);
            cs = saturate(s1 - s0);
        }

        float ca = cs * sop;
        float fa = cf * op;
        float ov = ca + fa * (1.0 - ca);
        cover = ov;
        if (ov > 0.00001)
            fill = (spaint * ca + fpaint * fa * (1.0 - ca)) /
               ov;
        /* SOMBRA de la línea: misma fórmula con la línea
           desplazada en espacio de PANTALLA (soff_l); el
           envoltorio a [-0.5,0.5) mantiene la banda entera
           aunque cruce el borde de celda (el patrón de
           líneas es exactamente periódico) */
        if (shop > 0.0) {
            float2 sl = local - soff_l;
            sl -= floor(sl + 0.5);
            float dsh;
            if (st < 6.5)
                dsh = abs(sl.y) - rad;
            else
                dsh = abs(sl.x) - rad;
            float sfe = feather + sbr * rad;
            float styp_eff = (sbr > 0.0) ? styp : 0.0;
            float dc = (st < 6.5) ? abs(sl.y) : abs(sl.x);
            sh_a = shop * shadow_cov(dsh, feather, sfe, rad,
                         styp_eff, dc);
        }
        /* BRILLO/NEON: mismo halo que las formas SDF */
        if (glo > 0.0) {
            float grr = glo * 0.5 * rad + aa;
            float gk = saturate(1.0 - d / grr);
            gl_a = glo * gk * gk;
        }
    }

    /* CENTELLEO (Fase 4 + Paso B POR RANURA): factor de
       atenuación con fase aleatoria por celda, con el
       parámetro de ESTA ranura (se combina abajo con los
       demás factores comunes de TODA la salida) */
    float tw = twinkle;
    if (slot > 0.5) tw = twinkle2;
    if (slot > 1.5) tw = twinkle3;
    if (slot > 2.5) tw = twinkle4;
    if (slot > 3.5) tw = twinkle5;
    if (slot > 4.5) tw = twinkle6;
    if (slot > 5.5) tw = twinkle7;
    if (slot > 6.5) tw = twinkle8;
    float tws = twinkle_speed;
    if (slot > 0.5) tws = twinkle_speed2;
    if (slot > 1.5) tws = twinkle_speed3;
    if (slot > 2.5) tws = twinkle_speed4;
    if (slot > 3.5) tws = twinkle_speed5;
    if (slot > 4.5) tws = twinkle_speed6;
    if (slot > 5.5) tws = twinkle_speed7;
    if (slot > 6.5) tws = twinkle_speed8;
    float twf = 1.0;
    if (tw > 0.0) {
        float hp = hash12(gid + float2(3.7, 57.1));
        float ph = frac(time * tws + hp);
        float w = 0.5 + 0.5 * sin(ph * 6.2831853);
        twf = 1.0 - tw * w;
    }

    /* VIÑETA (Mezclador — Fase 6): gradiente radial de
       TRANSPARENCIA que atenúa SÓLO las formas desde las
       esquinas — el fondo no se toca ni se tiñe. rn = 0 en
       el centro y 1 en la esquina; t a mano para que 0 %
       no divida entre 0 en el smoothstep. vert_in.uv no se
       muta (el pliegue del espejo trabaja sobre sp). */
    float vign_rn = length((vert_in.uv - 0.5) * 2.0) * 0.7071068;
    float vign_t = saturate((vign_rn - (1.0 - vignette)) /
                   max(vignette, 0.0001));
    float vig = vign_t * vign_t * (3.0 - 2.0 * vign_t);

    /* FACTORES COMUNOS (Categoría 4): la caída del
       desplazamiento (extremos de la celda; en los demás
       modos dfade = 1), el centelleo, la visibilidad (sin
       cobertura la forma no se pinta), la opacidad GENERAL
       (de TODA la mezcla; NUNCA toca al fondo) y la viñeta
       atenúan IGUAL la forma, su sombra y su brillo: si la
       forma se apaga, su acabado también. La opacidad de
       relleno/contorno se aplica ya DENTRO de la composición
       de cada rama, antes de estos factores, para que todo
       componga antes. */
    float comm = dfade * (1.0 - hidden) * twf * global_opacity *
                 (1.0 - vig);
    cover *= comm;
    sh_a *= comm;
    gl_a *= comm;

    /* TONO (Fase 4 + Paso B POR RANURA): giro de tono
       aleatorio con la variación de ESTA ranura */
    float hvar = hue_var;
    if (slot > 0.5) hvar = hue_var2;
    if (slot > 1.5) hvar = hue_var3;
    if (slot > 2.5) hvar = hue_var4;
    if (slot > 3.5) hvar = hue_var5;
    if (slot > 4.5) hvar = hue_var6;
    if (slot > 5.5) hvar = hue_var7;
    if (slot > 6.5) hvar = hue_var8;
    if (hvar > 0.0) {
        float hh = hash12(gid + float2(89.3, 31.7));
        fill = hue_rotate(fill, hh * hvar);
        /* el resplandor tiene COLOR PROPIO: no se rota */
    }

    /* COMPOSICIÓN (Categoría 2 + Categoría 4): fondo →
       SOMBRA → BRILLO → FORMA, con fórmula "over" en alfa
       recto en cada paso. cover = cobertura de la forma YA
       con sus opacidades y factores comunes; sh_a/gl_a sus
       coberturas; ba = alfa del FONDO con su propia opacidad
       (0 si no se pinta). Con defaults (ba = 0 o 1 y acabado
       apagado) el resultado coincide con la fórmula
       anterior. */
    float ba = paint_bg * bg_color.a * bg_opacity;
    float3 rgb = bg_color.rgb;
    float alpha = ba;
    if (sh_a > 0.00001) {
        float na = sh_a + alpha * (1.0 - sh_a);
        rgb = (shcol.rgb * sh_a + rgb * alpha * (1.0 - sh_a)) /
          na;
        alpha = na;
    }
    if (gl_a > 0.00001) {
        float na = gl_a + alpha * (1.0 - gl_a);
        rgb = (glowc.rgb * gl_a + rgb * alpha * (1.0 - gl_a)) /
          na;
        alpha = na;
    }
    if (cover > 0.00001) {
        float na = cover + alpha * (1.0 - cover);
        rgb = (fill * cover + rgb * alpha * (1.0 - cover)) / na;
        alpha = na;
    }

    return float4(rgb, alpha);
}

technique Draw
{
    pass
    {
        vertex_shader = VSDefault(vert_in);
        pixel_shader  = PSPattern(vert_in);
    }
}
)";

static gs_effect_t *g_effect = nullptr;
static gs_eparam_t *g_p_resolution = nullptr;
static gs_eparam_t *g_p_shape_color = nullptr;
static gs_eparam_t *g_p_bg_color = nullptr;
static gs_eparam_t *g_p_bg_opacity = nullptr;
static gs_eparam_t *g_p_density = nullptr;
static gs_eparam_t *g_p_grid_type = nullptr;
static gs_eparam_t *g_p_mirror_axis = nullptr;
static gs_eparam_t *g_p_mirror_count = nullptr;
static gs_eparam_t *g_p_size = nullptr;
static gs_eparam_t *g_p_paint_bg = nullptr;
static gs_eparam_t *g_p_shape_type = nullptr;
static gs_eparam_t *g_p_angle = nullptr;
static gs_eparam_t *g_p_vignette = nullptr;
static gs_eparam_t *g_p_scroll = nullptr;
static gs_eparam_t *g_p_gid_bias = nullptr;
static gs_eparam_t *g_p_grain_bias = nullptr;
static gs_eparam_t *g_p_shape2_type = nullptr;
static gs_eparam_t *g_p_mix_amount = nullptr;
static gs_eparam_t *g_p_time = nullptr;
static gs_eparam_t *g_p_edge[8] = {};
static gs_eparam_t *g_p_pulse_p[8] = {};
static gs_eparam_t *g_p_disp_mode[8] = {};
static gs_eparam_t *g_p_disp_amt[8] = {};
static gs_eparam_t *g_p_disp_freq[8] = {};
static gs_eparam_t *g_p_sides[8] = {};
static gs_eparam_t *g_p_stroke[8] = {};
static gs_eparam_t *g_p_global_opacity = nullptr;
static gs_eparam_t *g_p_opacity[8] = {};
static gs_eparam_t *g_p_stroke_color[8] = {};
static gs_eparam_t *g_p_stroke_opacity[8] = {};
static gs_eparam_t *g_p_fill_grad[8] = {};
static gs_eparam_t *g_p_fill_grad_color[8] = {};
static gs_eparam_t *g_p_stroke_grad[8] = {};
static gs_eparam_t *g_p_stroke_grad_color[8] = {};
static gs_eparam_t *g_p_fill_grad_type[8] = {};
static gs_eparam_t *g_p_fill_grad_invert[8] = {};
static gs_eparam_t *g_p_fill_grad_dir[8] = {};
static gs_eparam_t *g_p_stroke_grad_type[8] = {};
static gs_eparam_t *g_p_stroke_grad_invert[8] = {};
static gs_eparam_t *g_p_stroke_grad_dir[8] = {};
static gs_eparam_t *g_p_grain[8] = {};
static gs_eparam_t *g_p_grain_scale[8] = {};
static gs_eparam_t *g_p_glow[8] = {};
static gs_eparam_t *g_p_glow_color[8] = {};
static gs_eparam_t *g_p_shadow[8] = {};
static gs_eparam_t *g_p_shadow_angle[8] = {};
static gs_eparam_t *g_p_shadow_dist[8] = {};
static gs_eparam_t *g_p_shadow_blur_type[8] = {};
static gs_eparam_t *g_p_shadow_blur[8] = {};
static gs_eparam_t *g_p_shadow_color[8] = {};
static gs_eparam_t *g_p_ftex[8] = {};
static gs_eparam_t *g_p_ftex_ok[8] = {};
static gs_eparam_t *g_p_ftex_size[8] = {};
static const char *const var_bases[8] = {
    "vis_mode", "vis_amount", "vis_speed", "twinkle",
    "twinkle_speed", "size_var", "rot_var", "hue_var",
};

static gs_eparam_t *g_p_var[8][8] = {};
static gs_eparam_t *g_p_tex[8] = {};
static gs_eparam_t *g_p_tex_ok[8] = {};
static gs_eparam_t *g_p_tex_size[8] = {};
static gs_eparam_t *g_p_shape_count = nullptr;
static gs_eparam_t *g_p_shape_extra[6] = {};
static const char *const shape_extra_names[6] = {
    "shape3_type", "shape4_type", "shape5_type",
    "shape6_type", "shape7_type", "shape8_type",
};

static gs_eparam_t *g_p_shape_color_extra[7] = {};
static const char *const color_param_names[7] = {
    "shape_color2", "shape_color3", "shape_color4",
    "shape_color5", "shape_color6", "shape_color7",
    "shape_color8",
};

static gs_eparam_t *g_p_size_extra[7] = {};
static const char *const size_param_names[7] = {
    "size2", "size3", "size4", "size5", "size6", "size7", "size8",
};

static gs_eparam_t *g_p_angle_extra[7] = {};
static const char *const angle_param_names[7] = {
    "angle2", "angle3", "angle4", "angle5", "angle6", "angle7", "angle8",
};

static gs_texture_t *g_dummy_tex = nullptr;

static void slot_params(gs_eparam_t **out, const char *base)
{
    for (int i = 0; i < 8; i++) {
        char nm[64];
        if (i == 0)
            snprintf(nm, sizeof nm, "%s", base);
        else
            snprintf(nm, sizeof nm, "%s%d", base, i + 1);
        out[i] = gs_effect_get_param_by_name(g_effect, nm);
    }
}

static void patterns_ensure_effect(void)
{
    if (g_effect)
        return;

    char *error = nullptr;
    g_effect = gs_effect_create(pattern_effect, "patterns.effect",
                    &error);
    if (!g_effect) {
        blog(LOG_ERROR, "[Patterns+] Error al crear el shader: %s",
             error ? error : "(desconocido)");
    } else {
        g_p_resolution = gs_effect_get_param_by_name(g_effect, "resolution");
        g_p_shape_color = gs_effect_get_param_by_name(g_effect, "shape_color");
        g_p_bg_color = gs_effect_get_param_by_name(g_effect, "bg_color");
        g_p_bg_opacity = gs_effect_get_param_by_name(g_effect,
                             "bg_opacity");
        g_p_density = gs_effect_get_param_by_name(g_effect, "density");
        g_p_grid_type = gs_effect_get_param_by_name(g_effect,
                            "grid_type");
        g_p_mirror_axis = gs_effect_get_param_by_name(g_effect,
                            "mirror_axis");
        g_p_mirror_count = gs_effect_get_param_by_name(g_effect,
                            "mirror_count");
        g_p_size = gs_effect_get_param_by_name(g_effect, "size");
        g_p_paint_bg = gs_effect_get_param_by_name(g_effect, "paint_bg");
        g_p_shape_type = gs_effect_get_param_by_name(g_effect,
                                  "shape_type");
        g_p_angle = gs_effect_get_param_by_name(g_effect, "angle");
        g_p_vignette = gs_effect_get_param_by_name(g_effect, "vignette");
        g_p_scroll = gs_effect_get_param_by_name(g_effect, "scroll");
        g_p_gid_bias = gs_effect_get_param_by_name(g_effect,
                                "gid_bias");
        g_p_grain_bias = gs_effect_get_param_by_name(g_effect,
                                 "grain_bias");
        g_p_shape2_type = gs_effect_get_param_by_name(g_effect,
                                  "shape2_type");
        g_p_mix_amount = gs_effect_get_param_by_name(g_effect,
                             "mix_amount");
        g_p_global_opacity = gs_effect_get_param_by_name(g_effect,
                                 "global_opacity");
        g_p_time = gs_effect_get_param_by_name(g_effect, "time");
        g_p_shape_count = gs_effect_get_param_by_name(g_effect,
                               "shape_count");
        for (int i = 0; i < 6; i++)
            g_p_shape_extra[i] = gs_effect_get_param_by_name(
                g_effect, shape_extra_names[i]);
        for (int i = 0; i < 7; i++) {
            g_p_shape_color_extra[i] = gs_effect_get_param_by_name(
                g_effect, color_param_names[i]);
            g_p_size_extra[i] = gs_effect_get_param_by_name(
                g_effect, size_param_names[i]);
            g_p_angle_extra[i] = gs_effect_get_param_by_name(
                g_effect, angle_param_names[i]);
        }
        slot_params(g_p_edge, "edge_smooth");
        slot_params(g_p_pulse_p, "pulse");
        slot_params(g_p_disp_mode, "disp_mode");
        slot_params(g_p_disp_amt, "disp_amt");
        slot_params(g_p_disp_freq, "disp_freq");
        slot_params(g_p_sides, "polygon_sides");
        slot_params(g_p_stroke, "stroke");
        slot_params(g_p_opacity, "opacity");
        slot_params(g_p_stroke_color, "stroke_color");
        slot_params(g_p_stroke_opacity, "stroke_opacity");
        slot_params(g_p_fill_grad, "fill_grad");
        slot_params(g_p_fill_grad_color, "fill_grad_color");
        slot_params(g_p_stroke_grad, "stroke_grad");
        slot_params(g_p_stroke_grad_color, "stroke_grad_color");
        slot_params(g_p_fill_grad_type, "fill_grad_type");
        slot_params(g_p_fill_grad_invert, "fill_grad_invert");
        slot_params(g_p_fill_grad_dir, "fill_grad_dir");
        slot_params(g_p_stroke_grad_type, "stroke_grad_type");
        slot_params(g_p_stroke_grad_invert, "stroke_grad_invert");
        slot_params(g_p_stroke_grad_dir, "stroke_grad_dir");
        slot_params(g_p_grain, "grain");
        slot_params(g_p_grain_scale, "grain_scale");
        slot_params(g_p_glow, "glow");
        slot_params(g_p_glow_color, "glow_color");
        slot_params(g_p_shadow, "shadow");
        slot_params(g_p_shadow_angle, "shadow_angle");
        slot_params(g_p_shadow_dist, "shadow_dist");
        slot_params(g_p_shadow_blur_type, "shadow_blur_type");
        slot_params(g_p_shadow_blur, "shadow_blur");
        slot_params(g_p_shadow_color, "shadow_color");
        slot_params(g_p_ftex, "ftex");
        slot_params(g_p_ftex_ok, "ftex_ok");
        slot_params(g_p_ftex_size, "ftex_size");
        for (int f = 0; f < 8; f++)
            slot_params(g_p_var[f], var_bases[f]);
        slot_params(g_p_tex, "tex");
        slot_params(g_p_tex_ok, "tex_ok");
        slot_params(g_p_tex_size, "tex_size");
        if (!g_dummy_tex) {
            const uint8_t *levels[1] = {nullptr};
            const uint8_t clear[4] = {0, 0, 0, 0};
            levels[0] = clear;
            g_dummy_tex = gs_texture_create(1, 1, GS_RGBA, 1, levels,
                                0);
        }
    }
    if (error)
        bfree(error);
}

struct PatternsSource {
    obs_source_t *source = nullptr;

    Background background;
    Shapes shapes;
    General general;
    Motion motion;
    TextureLayer textures;
    AudioReactive audio;
    double audio_tx = 0.0;
    double audio_ty = 0.0;

    gs_effect_t *effect = nullptr;
    vec4 shape_colors[Shapes::kMax]{};
    vec4 shape_colors_srgb[Shapes::kMax]{};
    vec4 stroke_colors[Shapes::kMax]{};
    vec4 stroke_colors_srgb[Shapes::kMax]{};
    vec4 fill_grads[Shapes::kMax]{};
    vec4 fill_grads_srgb[Shapes::kMax]{};
    vec4 stroke_grads[Shapes::kMax]{};
    vec4 stroke_grads_srgb[Shapes::kMax]{};
    vec4 glow_colors[Shapes::kMax]{};
    vec4 glow_colors_srgb[Shapes::kMax]{};
    vec4 shadow_colors[Shapes::kMax]{};
    vec4 shadow_colors_srgb[Shapes::kMax]{};
    vec4 bg_color{};
    vec4 bg_color_srgb{};
    explicit PatternsSource(obs_source_t *source_) : source(source_) {}
};

static const char *patterns_get_name(void *)
{
    return obs_module_text("PatternSource");
}

static const int64_t SETTINGS_VERSION = 2;

static void migrate_settings(obs_data_t *settings)
{
    const int64_t ver = obs_data_get_int(settings, "settings_version");
    if (ver >= SETTINGS_VERSION)
        return;

    if (ver < 2) {
        shapes_migrate(settings);
    }
    obs_data_set_int(settings, "settings_version", SETTINGS_VERSION);
}

static void patterns_update(void *data, obs_data_t *settings)
{
    auto *s = static_cast<PatternsSource *>(data);
    migrate_settings(settings);

    background_update(settings, s->background);
    shapes_update(settings, s->shapes);
    mixer_update(settings, s->general, s->motion);
    if (!mix_active(s->shapes.count))
        s->general.mix = 0;
    textures_update(s->shapes, s->textures, s->source);
    audio_sync(s->audio, s->motion.audio_move,
               s->motion.audio_source);

    for (int i = 0; i < Shapes::kMax; i++) {
        vec4_from_rgba(&s->shape_colors[i], s->shapes.color[i]);
        vec4_from_rgba_srgb(&s->shape_colors_srgb[i],
                    s->shapes.color[i]);
        vec4_from_rgba(&s->stroke_colors[i],
                s->shapes.stroke_color[i]);
        vec4_from_rgba_srgb(&s->stroke_colors_srgb[i],
                    s->shapes.stroke_color[i]);
        vec4_from_rgba(&s->fill_grads[i],
                s->shapes.fill_grad_color[i]);
        vec4_from_rgba_srgb(&s->fill_grads_srgb[i],
                    s->shapes.fill_grad_color[i]);
        vec4_from_rgba(&s->stroke_grads[i],
                s->shapes.stroke_grad_color[i]);
        vec4_from_rgba_srgb(&s->stroke_grads_srgb[i],
                    s->shapes.stroke_grad_color[i]);
        vec4_from_rgba(&s->glow_colors[i],
                s->shapes.glow_color[i]);
        vec4_from_rgba_srgb(&s->glow_colors_srgb[i],
                    s->shapes.glow_color[i]);
        vec4_from_rgba(&s->shadow_colors[i],
                s->shapes.shadow_color[i]);
        vec4_from_rgba_srgb(&s->shadow_colors_srgb[i],
                    s->shapes.shadow_color[i]);
    }
    vec4_from_rgba(&s->bg_color, s->background.color);
    vec4_from_rgba_srgb(&s->bg_color_srgb, s->background.color);
}

static void *patterns_create(obs_data_t *settings, obs_source_t *source)
{
    auto *s = new PatternsSource(source);

    obs_enter_graphics();
    patterns_ensure_effect();
    s->effect = g_effect;
    obs_leave_graphics();
    patterns_update(s, settings);
    return s;
}

static void patterns_destroy(void *data)
{
    auto *s = static_cast<PatternsSource *>(data);
    textures_free(s->textures);
    audio_free(s->audio);
    delete s;
}

static void patterns_get_defaults(obs_data_t *settings)
{
    presets_defaults(settings);
    background_defaults(settings);
    shapes_defaults(settings);
    mixer_defaults(settings);
}

#define PATTERNS_VERSION "1.0.0"

static obs_properties_t *patterns_get_properties(void *data)
{
    auto *s = static_cast<PatternsSource *>(data);
    obs_properties_t *props = obs_properties_create();
    presets_properties(props, s ? s->source : nullptr);
    background_properties(props);
    shapes_properties(props, s ? s->source : nullptr);
    mixer_properties(props);

    int count = 1;
    if (s && s->source) {
        obs_data_t *settings = obs_source_get_settings(s->source);
        if (settings) {
            count = (int)obs_data_get_int(settings, "shape_count");
            obs_data_release(settings);
        }
    }
    obs_property_t *mix = obs_properties_get(props, "mix");
    if (mix)
        obs_property_set_visible(mix, mix_active(count));

    obs_properties_add_text(
        props, "signature",
        "<a href=\"https://github.com/SimonDelMuseo/"
        "PatternsPlus-source-for-OBS/releases\">Patterns+</a> ("
        PATTERNS_VERSION ") by "
        "<a href=\"https://simondelmuseo.github.io/estudio33/\">"
        "SimónDelMuseo</a>",
        OBS_TEXT_INFO);
    return props;
}

static void patterns_canvas(uint32_t *cx, uint32_t *cy)
{
    struct obs_video_info ovi;
    if (obs_get_video_info(&ovi)) {
        *cx = ovi.base_width;
        *cy = ovi.base_height;
    } else {
        *cx = PATTERNS_CX;
        *cy = PATTERNS_CY;
    }
}

static uint32_t patterns_get_width(void *)
{
    uint32_t cx = 0, cy = 0;
    patterns_canvas(&cx, &cy);
    return cx;
}

static uint32_t patterns_get_height(void *)
{
    uint32_t cx = 0, cy = 0;
    patterns_canvas(&cx, &cy);
    return cy;
}

static double wrap_cell(double v, double cell)
{
    double m = fmod(v, cell);
    if (m < 0.0)
        m += cell;
    return m;
}

static void wrap_scroll(bool wrap_line, bool slot0_lines,
                double line_angle, int gridt, double cell,
                double sx_raw, double sy_raw,
                double &sx, double &sy,
                double &bias_gx, double &bias_gy)
{
    if (wrap_line) {
        const double rc = cos(line_angle);
        const double rs = sin(line_angle);
        const double gx = sx_raw * rc - sy_raw * rs;
        const double gy = sx_raw * rs + sy_raw * rc;
        const double gxw = wrap_cell(gx, cell);
        const double gyw = wrap_cell(gy, cell);
        sx = gxw * rc + gyw * rs;
        sy = gyw * rc - gxw * rs;
        if (slot0_lines) {
            bias_gx = floor((gxw - gx) / cell + 0.5);
            bias_gy = floor((gyw - gy) / cell + 0.5);
        } else {
            bias_gx = floor((sx - sx_raw) / cell + 0.5);
            bias_gy = floor((sy - sy_raw) / cell + 0.5);
        }
    } else if (gridt == GRID_DIAMOND) {
        const double rc = 0.7071067811865476;
        const double gx = sx_raw * rc - sy_raw * rc;
        const double gy = sx_raw * rc + sy_raw * rc;
        const double gxw = wrap_cell(gx, cell);
        const double gyw = wrap_cell(gy, cell);
        sx = gxw * rc + gyw * rc;
        sy = gyw * rc - gxw * rc;
        bias_gx = floor((gxw - gx) / cell + 0.5);
        bias_gy = floor((gyw - gy) / cell + 0.5);
    } else if (gridt == GRID_STAGGERED ||
           gridt == GRID_HEX) {
        const double hy = gridt == GRID_HEX ?
                  cell * 0.8660254 : cell;
        sx = wrap_cell(sx_raw, cell);
        sy = wrap_cell(sy_raw, 2.0 * hy);
        bias_gx = floor((sx - sx_raw) / cell + 0.5);
        bias_gy = floor((sy - sy_raw) / hy + 0.5);
    } else if (gridt == GRID_POLAR) {
        sx = wrap_cell(sx_raw, cell);
        sy = wrap_cell(sy_raw, cell);
        bias_gx = floor((sy - sy_raw) / cell + 0.5);
        bias_gy = floor((sx - sx_raw) / cell + 0.5);
    } else {
        sx = wrap_cell(sx_raw, cell);
        sy = wrap_cell(sy_raw, cell);
        bias_gx = floor((sx - sx_raw) / cell + 0.5);
        bias_gy = floor((sy - sy_raw) / cell + 0.5);
    }
}

static double hash_n(double n)
{
    double m = fmod(n, 4294967296.0);
    if (m < 0.0)
        m += 4294967296.0;
    uint32_t x = (uint32_t)m;
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;
    return (double)x * (1.0 / 4294967296.0);
}

static double vnoise(double x)
{
    const double i = floor(x);
    const double fr = x - i;
    const double u = fr * fr * (3.0 - 2.0 * fr);
    const double a = hash_n(i);
    const double b = hash_n(i + 1.0);
    return a + (b - a) * u;
}

static void patterns_video_render(void *data, gs_effect_t *)
{
    auto *s = static_cast<PatternsSource *>(data);
    if (!s->effect || !g_p_resolution)
        return;
    const bool linear_srgb = gs_get_linear_srgb() || !s->background.paint;
    const bool previous = gs_framebuffer_srgb_enabled();
    gs_enable_framebuffer_srgb(linear_srgb);

    const vec4 *shape_cols = linear_srgb ? s->shape_colors_srgb
                         : s->shape_colors;
    const vec4 *stk_cols = linear_srgb ? s->stroke_colors_srgb
                       : s->stroke_colors;
    const vec4 *fg_cols = linear_srgb ? s->fill_grads_srgb
                      : s->fill_grads;
    const vec4 *sg_cols = linear_srgb ? s->stroke_grads_srgb
                      : s->stroke_grads;
    const vec4 *gl_cols = linear_srgb ? s->glow_colors_srgb
                      : s->glow_colors;
    const vec4 *sh_cols = linear_srgb ? s->shadow_colors_srgb
                      : s->shadow_colors;
    const vec4 &bg = linear_srgb ? s->bg_color_srgb : s->bg_color;

    uint32_t cx = 0, cy = 0;
    patterns_canvas(&cx, &cy);
    struct vec2 resolution;
    vec2_set(&resolution, (float)cx, (float)cy);

    const double t = (double)os_gettime_ns() * 1e-9;
    audio_tick(s->audio, t);
    const float kg = s->motion.audio_move
                 ? s->motion.audio_intensity * 0.01f
                 : 0.0f;
    const float bass_g = audio_mix(s->audio, AUDIO_BASS) * kg;
    const float mid_g = audio_mix(s->audio, AUDIO_MID) * kg;
    const float treb_g = audio_mix(s->audio, AUDIO_TREBLE) * kg;
    double angles_rad[Shapes::kMax];
    for (int i = 0; i < Shapes::kMax; i++) {
        double deg = (double)s->shapes.rotation[i];
        deg += s->shapes.auto_speed[i] * t;
        deg += (double)mid_g * 180.0;
        deg = fmod(deg, 360.0);
        if (deg < 0.0)
            deg += 360.0;
        angles_rad[i] = deg * 0.017453292519943295;
    }

    const double cell = (double)cx /
                (double)(s->general.density > 0 ? s->general.density : 1);
    const double move_rad =
                (double)s->motion.angle * 0.017453292519943295;
    double sx = 0.0;
    double sy = 0.0;
    const double mf = s->motion.freq > 0.01 ? s->motion.freq : 0.01;
    switch (s->motion.type) {
    case MOVE_TRIANGLE: {
        const double amp = s->motion.speed / (2.0 * mf);
        double ph = fmod(t * mf, 1.0);
        if (ph < 0.0)
            ph += 1.0;
        const double w = ph < 0.5 ? 2.0 * ph : 2.0 - 2.0 * ph;
        sx = amp * w * cos(move_rad);
        sy = -amp * w * sin(move_rad);
        break;
    }
    case MOVE_BOUNCE: {
        const double amp = s->motion.speed / (4.0 * mf);
        double ph = fmod(t * mf, 1.0);
        if (ph < 0.0)
            ph += 1.0;
        const double x2 = 2.0 * ph - 1.0;
        const double w = 1.0 - x2 * x2;
        sx = amp * w * cos(move_rad);
        sy = -amp * w * sin(move_rad);
        break;
    }
    case MOVE_EASE: {
        const double amp = s->motion.speed /
                   (3.14159265358979323846 * mf);
        double ph = fmod(t * mf, 1.0);
        if (ph < 0.0)
            ph += 1.0;
        const double w = 0.5 - 0.5 *
                   cos(6.283185307179586 * ph);
        sx = amp * w * cos(move_rad);
        sy = -amp * w * sin(move_rad);
        break;
    }
    case MOVE_ORBIT: {
        const double r = s->motion.speed /
                   (6.283185307179586 * mf);
        const double th = 6.283185307179586 * mf * t +
                   move_rad;
        sx = r * cos(th);
        sy = -r * sin(th);
        break;
    }
    case MOVE_RANDOM: {
        const double amp = s->motion.speed / mf;
        const double u = t * mf;
        sx = 2.0 * amp * (vnoise(u) - 0.5);
        sy = 2.0 * amp *
             (vnoise(u + 4096.0) - 0.5);
        break;
    }
    case MOVE_LINEAR:
    default: {
        const double travel = s->motion.speed * t;
        sx = travel * cos(move_rad);
        sy = -travel * sin(move_rad);
        break;
    }
    }

    if (s->motion.audio_move && s->audio.dt > 0.0) {
        const double gain = cell < 500.0 ? cell : 500.0;
        const double step =
            (double)treb_g * gain * 2.0 * s->audio.dt;
        s->audio_tx += step * cos(move_rad);
        s->audio_ty -= step * sin(move_rad);
    }
    sx += s->audio_tx;
    sy += s->audio_ty;

    bool any_lines = false;
    int line_slot = 0;
    for (int i = 0; i < s->shapes.count; i++) {
        if (s->shapes.types[i] >= SHAPE_LINES_H &&
            s->shapes.types[i] <= SHAPE_LINES_V) {
            line_slot = i;
            any_lines = true;
            break;
        }
    }
    const double sx_raw = sx;
    const double sy_raw = sy;
    const int gridt = s->general.grid_type;
    const bool base_lines =
        s->shapes.types[0] >= SHAPE_LINES_H &&
        s->shapes.types[0] <= SHAPE_LINES_V;
    const bool wrap_line_space = any_lines &&
        (base_lines || gridt == GRID_SQUARE);
    double bias_gx = 0.0;
    double bias_gy = 0.0;
    wrap_scroll(wrap_line_space, base_lines,
            angles_rad[line_slot], gridt, cell,
            sx_raw, sy_raw, sx, sy, bias_gx, bias_gy);
    const double grain_bx = sx - sx_raw;
    const double grain_by = sy - sy_raw;

    double dx = 0.0;
    double dy = 0.0;
    if (s->motion.drift > 0.0 && s->motion.drift_speed > 0.0) {
        const double p = 6.283185307179586 *
                 s->motion.drift_speed * t;
        dx = s->motion.drift * sin(p);
        dy = s->motion.drift * sin(p * 0.6180339887498949 +
                       1.5707963267948966);
    }

    double pulses[Shapes::kMax];
    for (int i = 0; i < Shapes::kMax; i++) {
        double p = 0.0;
        if (s->shapes.pulse[i] > 0 && s->shapes.pulse_speed[i] > 0.0)
            p = (double)s->shapes.pulse[i] * 0.01 *
            sin(6.283185307179586 *
                s->shapes.pulse_speed[i] * t);
        p += (double)bass_g * 0.6;
        if (p > 1.0)
            p = 1.0;
        pulses[i] = p;
    }
    const float tvar = (float)fmod(t, 600.0);
    struct vec2 scroll;
    vec2_set(&scroll, (float)(sx + dx), (float)(sy + dy));

    gs_effect_set_vec2(g_p_resolution, &resolution);
    gs_effect_set_vec4(g_p_shape_color, &shape_cols[0]);
    for (int i = 0; i < 7; i++) {
        if (g_p_shape_color_extra[i])
            gs_effect_set_vec4(g_p_shape_color_extra[i],
                        &shape_cols[i + 1]);
    }
    gs_effect_set_vec4(g_p_bg_color, &bg);
    gs_effect_set_float(g_p_bg_opacity,
                (float)s->background.opacity * 0.01f);
    gs_effect_set_float(g_p_density, (float)s->general.density);
    gs_effect_set_float(g_p_grid_type,
                (float)s->general.grid_type);
    gs_effect_set_float(g_p_mirror_axis,
                (float)s->general.mirror_axis);
    gs_effect_set_float(g_p_mirror_count,
                (float)s->general.mirror_count);
    gs_effect_set_float(g_p_size, (float)s->shapes.size[0] * 0.01f);
    for (int i = 0; i < 7; i++) {
        if (g_p_size_extra[i])
            gs_effect_set_float(g_p_size_extra[i],
                        (float)s->shapes.size[i + 1] * 0.01f);
    }
    gs_effect_set_float(g_p_paint_bg, s->background.paint ? 1.0f : 0.0f);
    gs_effect_set_float(g_p_shape_type, (float)s->shapes.types[0]);
    gs_effect_set_float(g_p_angle, (float)angles_rad[0]);
    for (int i = 0; i < 7; i++) {
        if (g_p_angle_extra[i])
            gs_effect_set_float(g_p_angle_extra[i],
                        (float)angles_rad[i + 1]);
    }
    gs_effect_set_float(g_p_vignette,
                (float)s->general.vignette * 0.01f);
    gs_effect_set_vec2(g_p_scroll, &scroll);
    struct vec2 bias_vec;
    vec2_set(&bias_vec, (float)bias_gx, (float)bias_gy);
    gs_effect_set_vec2(g_p_gid_bias, &bias_vec);
    struct vec2 grain_vec;
    vec2_set(&grain_vec, (float)grain_bx, (float)grain_by);
    gs_effect_set_vec2(g_p_grain_bias, &grain_vec);
    gs_effect_set_float(g_p_shape2_type, (float)s->shapes.types[1]);
    for (int i = 0; i < 6; i++) {
        if (g_p_shape_extra[i])
            gs_effect_set_float(g_p_shape_extra[i],
                        (float)s->shapes.types[i + 2]);
    }
    gs_effect_set_float(g_p_shape_count, (float)s->shapes.count);
    gs_effect_set_float(g_p_mix_amount,
                (float)s->general.mix * 0.01f);
    gs_effect_set_float(g_p_global_opacity,
                (float)s->general.opacity * 0.01f);

    for (int i = 0; i < 8; i++) {
        if (g_p_edge[i])
            gs_effect_set_float(g_p_edge[i],
                        (float)s->shapes.edge_smooth[i] * 0.01f);
        if (g_p_pulse_p[i])
            gs_effect_set_float(g_p_pulse_p[i], (float)pulses[i]);
        if (g_p_disp_mode[i])
            gs_effect_set_float(g_p_disp_mode[i],
                        (float)s->shapes.disp_mode[i]);
        if (g_p_disp_amt[i])
            gs_effect_set_float(g_p_disp_amt[i],
                        (float)s->shapes.disp_amt[i] * 0.01f);
        if (g_p_disp_freq[i])
            gs_effect_set_float(g_p_disp_freq[i],
                        (float)s->shapes.disp_freq[i]);
        if (g_p_sides[i])
            gs_effect_set_float(g_p_sides[i],
                        (float)s->shapes.polygon_sides[i]);
        if (g_p_stroke[i])
            gs_effect_set_float(g_p_stroke[i],
                        (float)s->shapes.stroke[i] * 0.01f);
        if (g_p_opacity[i])
            gs_effect_set_float(g_p_opacity[i],
                        (float)s->shapes.opacity[i] * 0.01f);
        if (g_p_stroke_color[i])
            gs_effect_set_vec4(g_p_stroke_color[i], &stk_cols[i]);
        if (g_p_stroke_opacity[i])
            gs_effect_set_float(g_p_stroke_opacity[i],
                        (float)s->shapes.stroke_opacity[i] * 0.01f);
        if (g_p_fill_grad[i])
            gs_effect_set_float(g_p_fill_grad[i],
                        s->shapes.fill_grad[i] ? 1.0f : 0.0f);
        if (g_p_fill_grad_color[i])
            gs_effect_set_vec4(g_p_fill_grad_color[i], &fg_cols[i]);
        if (g_p_stroke_grad[i])
            gs_effect_set_float(g_p_stroke_grad[i],
                        s->shapes.stroke_grad[i] ? 1.0f : 0.0f);
        if (g_p_stroke_grad_color[i])
            gs_effect_set_vec4(g_p_stroke_grad_color[i], &sg_cols[i]);
        if (g_p_fill_grad_type[i])
            gs_effect_set_float(g_p_fill_grad_type[i],
                        (float)s->shapes.fill_grad_type[i]);
        if (g_p_fill_grad_invert[i])
            gs_effect_set_float(g_p_fill_grad_invert[i],
                        s->shapes.fill_grad_invert[i] ? 1.0f : 0.0f);
        if (g_p_fill_grad_dir[i])
            gs_effect_set_float(g_p_fill_grad_dir[i],
                        (float)s->shapes.fill_grad_dir[i]);
        if (g_p_stroke_grad_type[i])
            gs_effect_set_float(g_p_stroke_grad_type[i],
                        (float)s->shapes.stroke_grad_type[i]);
        if (g_p_stroke_grad_invert[i])
            gs_effect_set_float(g_p_stroke_grad_invert[i],
                        s->shapes.stroke_grad_invert[i] ? 1.0f : 0.0f);
        if (g_p_stroke_grad_dir[i])
            gs_effect_set_float(g_p_stroke_grad_dir[i],
                        (float)s->shapes.stroke_grad_dir[i]);
        if (g_p_grain[i])
            gs_effect_set_float(g_p_grain[i],
                        (float)s->shapes.grain[i] * 0.01f);
        if (g_p_grain_scale[i])
            gs_effect_set_float(g_p_grain_scale[i],
                        (float)s->shapes.grain_scale[i]);
        if (g_p_glow[i])
            gs_effect_set_float(g_p_glow[i],
                        s->shapes.glow_on[i]
                            ? (float)s->shapes.glow[i] * 0.01f
                            : 0.0f);
        if (g_p_glow_color[i])
            gs_effect_set_vec4(g_p_glow_color[i], &gl_cols[i]);
        if (g_p_shadow[i])
            gs_effect_set_float(g_p_shadow[i],
                        s->shapes.shadow_on[i]
                            ? (float)s->shapes.shadow[i] * 0.01f
                            : 0.0f);
        if (g_p_shadow_angle[i])
            gs_effect_set_float(g_p_shadow_angle[i],
                        (float)s->shapes.shadow_angle[i]);
        if (g_p_shadow_dist[i])
            gs_effect_set_float(g_p_shadow_dist[i],
                        (float)s->shapes.shadow_dist[i]);
        if (g_p_shadow_blur_type[i])
            gs_effect_set_float(g_p_shadow_blur_type[i],
                        (float)s->shapes.shadow_blur_type[i]);
        if (g_p_shadow_blur[i])
            gs_effect_set_float(g_p_shadow_blur[i],
                        (float)s->shapes.shadow_blur[i] * 0.01f);
        if (g_p_shadow_color[i])
            gs_effect_set_vec4(g_p_shadow_color[i], &sh_cols[i]);
    }
    for (int f = 0; f < 8; f++) {
        for (int i = 0; i < 8; i++) {
            if (!g_p_var[f][i])
                continue;
            float v = 0.0f;
            switch (f) {
            case 0:
                v = (float)s->shapes.vis_mode[i];
                break;
            case 1:
                v = (float)s->shapes.vis_amount[i] * 0.01f;
                break;
            case 2:
                v = (float)s->shapes.vis_speed[i];
                break;
            case 3:
                v = (float)s->shapes.twinkle[i] * 0.01f;
                break;
            case 4:
                v = (float)s->shapes.twinkle_speed[i];
                break;
            case 5:
                v = (float)s->shapes.size_var[i] * 0.01f;
                break;
            case 6:
                v = (float)s->shapes.rotation_var[i] *
                0.017453292519943295f;
                break;
            default:
                v = (float)s->shapes.hue_var[i] *
                0.002777777777777778f;
                break;
            }
            gs_effect_set_float(g_p_var[f][i], v);
        }
    }
    gs_effect_set_float(g_p_time, tvar);
    SlotTextures tex{};
    textures_render(s->textures, tex);

    for (int i = 0; i < 8; i++) {
        if (g_p_tex[i])
            gs_effect_set_texture(g_p_tex[i],
 tex.tex[i] ? tex.tex[i] : g_dummy_tex);
        if (g_p_tex_ok[i])
            gs_effect_set_float(g_p_tex_ok[i],
                        tex.tex[i] ? 1.0f : 0.0f);
        struct vec2 tsize;
        vec2_set(&tsize, (float)(tex.cx[i] ? tex.cx[i] : 1),
             (float)(tex.cy[i] ? tex.cy[i] : 1));
        if (g_p_tex_size[i])
            gs_effect_set_vec2(g_p_tex_size[i], &tsize);
        if (g_p_ftex[i])
            gs_effect_set_texture(g_p_ftex[i],
                        tex.ftex[i] ? tex.ftex[i] : g_dummy_tex);
        if (g_p_ftex_ok[i])
            gs_effect_set_float(g_p_ftex_ok[i],
                        s->shapes.fill_tex_on[i] && tex.ftex[i]
                            ? 1.0f
                            : 0.0f);
        struct vec2 ftsize;
        vec2_set(&ftsize, (float)(tex.fcx[i] ? tex.fcx[i] : 1),
             (float)(tex.fcy[i] ? tex.fcy[i] : 1));
        if (g_p_ftex_size[i])
            gs_effect_set_vec2(g_p_ftex_size[i], &ftsize);
    }
    const bool px_on = s->motion.parallax && s->motion.px_scale > 0;

    if (!px_on) {
        while (gs_effect_loop(s->effect, "Draw"))
            gs_draw_sprite(nullptr, 0, cx, cy);
        gs_enable_framebuffer_srgb(previous);
        return;
    }

    if (s->background.paint) {
        gs_effect_set_float(g_p_paint_bg, 1.0f);
        gs_effect_set_float(g_p_global_opacity, 0.0f);
        while (gs_effect_loop(s->effect, "Draw"))
            gs_draw_sprite(nullptr, 0, cx, cy);
    }

    gs_effect_set_float(g_p_density, (float)s->general.density);
    gs_effect_set_vec2(g_p_scroll, &scroll);
    gs_effect_set_vec2(g_p_gid_bias, &bias_vec);
    gs_effect_set_vec2(g_p_grain_bias, &grain_vec);
    gs_effect_set_float(g_p_paint_bg, 0.0f);
    gs_effect_set_float(g_p_global_opacity,
                (float)s->general.opacity * 0.01f);
    while (gs_effect_loop(s->effect, "Draw"))
        gs_draw_sprite(nullptr, 0, cx, cy);

    {
        const double pf = s->motion.px_speed * 0.01;
        const double cell2 = cell * (s->motion.px_scale * 0.01);
        const double raw2x = sx_raw * pf;
        const double raw2y = sy_raw * pf;
        double wx = 0.0;
        double wy = 0.0;
        double b2x = 0.0;
        double b2y = 0.0;
        wrap_scroll(wrap_line_space, base_lines,
                angles_rad[line_slot], gridt, cell2,
                raw2x, raw2y, wx, wy, b2x, b2y);
        struct vec2 scroll2;
        vec2_set(&scroll2, (float)(wx + dx * pf),
             (float)(wy + dy * pf));
        struct vec2 bias2;
        vec2_set(&bias2, (float)b2x, (float)b2y);
        struct vec2 grain2;
        vec2_set(&grain2, (float)(wx - raw2x),
             (float)(wy - raw2y));
        const double density2 = (double)s->general.density *
                    (100.0 / (double)s->motion.px_scale);
        gs_effect_set_float(g_p_density, (float)density2);
        gs_effect_set_vec2(g_p_scroll, &scroll2);
        gs_effect_set_vec2(g_p_gid_bias, &bias2);
        gs_effect_set_vec2(g_p_grain_bias, &grain2);
        gs_effect_set_float(g_p_paint_bg, 0.0f);
        gs_effect_set_float(g_p_global_opacity,
                    (float)(s->general.opacity *
                        s->motion.px_opacity) * 0.0001f);
        while (gs_effect_loop(s->effect, "Draw"))
            gs_draw_sprite(nullptr, 0, cx, cy);
    }
    gs_enable_framebuffer_srgb(previous);
}

void patterns_source_register(void)
{
    obs_source_info info = {};
    info.id = "patterns_source";
    info.type = OBS_SOURCE_TYPE_INPUT;
    info.output_flags = OBS_SOURCE_VIDEO | OBS_SOURCE_CUSTOM_DRAW;
    info.get_name = patterns_get_name;
    info.create = patterns_create;
    info.destroy = patterns_destroy;
    info.update = patterns_update;
    info.get_defaults = patterns_get_defaults;
    info.get_properties = patterns_get_properties;
    info.get_width = patterns_get_width;
    info.get_height = patterns_get_height;
    info.video_render = patterns_video_render;
    info.icon_type = OBS_ICON_TYPE_IMAGE;
    obs_register_source(&info);
}
