/*******************************************************************************
* MIT License
*
* Copyright (c) 2025 Curtis McCoy
*
* Permission is hereby granted, free of charge, to any person obtaining a copy
* of this software and associated documentation files (the "Software"), to deal
* in the Software without restriction, including without limitation the rights
* to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
* copies of the Software, and to permit persons to whom the Software is
* furnished to do so, subject to the following conditions:
*
* The above copyright notice and this permission notice shall be included in all
* copies or substantial portions of the Software.
*
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
* IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
* FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
* LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
* OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
*/

#ifndef MCLIB_VECTOR_H_
#define MCLIB_VECTOR_H_

#include "types.h"

typedef struct vec2i {
  union {
    int i[2];
    struct {
      union { int x; int w; };
      union { int y; int h; };
    };
  };
} vec2i;

typedef struct vec3i {
  union {
    int i[3];
    struct {
      union {        int r; int u; };
      union { int y; int g; int v; };
      union { int z; int b; int w; };
    };
    struct {
      int x;
      vec2i yz;
    };
    vec2i xy;
    vec2i uv;
  };
} vec3i;
typedef vec3i color3i;

typedef struct vec3b {
  union {
    byte i[3];
    struct {
      union { byte x; byte r; };
      union { byte y; byte g; };
      union { byte z; byte b; };
    };
  };
} vec3b;
typedef vec3b color3b;

typedef struct vec4b {
  union {
    byte i[4];
    uint32_t value;
    struct {
      union { byte x; byte r; };
      union { byte y; byte g; };
      union { byte z; byte b; };
      union { byte w; byte a; };
    };
    vec3b xyz;
    vec3b rgb;
  };
} vec4b;
typedef vec4b color4b;

typedef struct vec2 {
  union {
    float f[2];
    float row[2];
    struct {
      union { float x; float w; float u; float s; float p; float i; };
      union { float y; float h; float v; float t; float q; float r; };
    };
  };
} vec2;
typedef vec2 inum;

typedef struct vec3 {
  union {
    float f[3];
    float row[3];
    struct {
      union {          float r; float u; };
      union { float y; float g; float v; };
      union { float z; float b; float w; float t; };
    };
    struct {
      float x;
      vec2 yz;
    };
    vec2 xy;
    vec2 uv;
  };
} vec3;
typedef vec3 color3;

typedef struct quat {
  union {
    float f[4];
    struct {
      float i, j, k, w;
    };
    struct {
      float x, y, z;
    };
    vec3 ijk;
  };
} quat;

typedef struct vec4 {
  union {
    float f[4];
    float row[4];
    struct {
      union {          float r; float i; float u; float p; };
      union { float y; float g; float j; float v; float q; };
      union { float z; float b; float k; float s; };
      union { float w; float a;          float t; };
    };
    struct {
      float x;
      union {
        vec3 yzw;
        vec2 yz;
      };
    };
    struct {
      union { vec2 xy; vec2 uv; vec2 pq; };
      union { vec2 zw; vec2 st; };
    };
    vec3 xyz;
    vec3 rgb;
    vec3 ijk;
    quat ijkw;
  };
} vec4;
typedef vec4 color4;

//     c d e     h       l   n o

// Size constants (generally for OpenGL functions)
#define v2floats  2
#define v3floats  3
#define v4floats  4
#define i2ints    2
#define i3ints    3
#define v2bytes   (sizeof(vec2))
#define v3bytes   (sizeof(vec3))
#define v4bytes   (sizeof(vec4))
#define i2bytes   (sizeof(vec2i))
#define i3bytes   (sizeof(vec3i))
#define b3bytes   (sizeof(color3b))
#define b4bytes   (sizeof(color4b))

// Vector constants

// MSVC is dumb and can't resolve the typed macros (v3zero) as constants
// so we have to make non-typed versions for static uses
#define svNzero     {.f={ 0 } }
#define svNx        {.f={ 1 } }
#define svNy        {.f={ 0, 1 } }
#define svNz        {.f={ 0, 0, 1 } }
#define svNw        {.f={ 0, 0, 0, 1 } }
#define sv2ones     {.f={ 1, 1 } }
#define sv3ones     {.f={ 1, 1, 1 } }
#define sv3right    {.f={ 1, 0, 0 } }
#define sv3up       {.f={ 0, 1, 0 } }
#define sv3front    {.f={ 0, 0, 1 } }
#define sv3left     {.f={-1, 0, 0 } }
#define sv3down     {.f={ 0,-1, 0 } }
#define sv3back     {.f={ 0, 0,-1 } }
#define sv4ones     {.f={ 1, 1, 1, 1 } }
#define siNzero     {.i={ 0 } }
#define siNx        {.i={ 1 } }
#define siNy        {.i={ 0, 1 } }
#define siNz        {.i={ 0, 0, 1 } }
#define si2ones     {.i={ 1, 1 } }
#define si3ones     {.i={ 1, 1, 1 } }
#define sc4black    {.f={ 0, 0, 0, 1 } }
#define sc4red      {.f={ 1, 0, 0, 1 } }
#define sc4green    {.f={ 0, 1, 0, 1 } }
#define sc4blue     {.f={ 0, 0, 1, 1 } }
#define sc4yellow   {.f={ 1, 1, 0, 1 } }
#define sc4cyan     {.f={ 0, 1, 1, 1 } }
#define sc4magenta  {.f={ 1, 0, 1, 1 } }
#define sc4white    {.f={ 1, 1, 1, 1 } }
#define sc4gray     {.f={.5,.5,.5, 1 } }
#define sb4black    {.i={   0,   0,   0, 255 } }
#define sb4red      {.i={ 255,   0,   0, 255 } }
#define sb4green    {.i={   0, 255,   0, 255 } }
#define sb4blue     {.i={   0,   0, 255, 255 } }
#define sb4yellow   {.i={ 255, 255,   0, 255 } }
#define sb4cyan     {.i={   0, 255, 255, 255 } }
#define sb4magenta  {.i={ 255,   0, 255, 255 } }
#define sb4white    {.i={ 255, 255, 255, 255 } }
#define sb4gray     {.i={ 128, 128, 128, 255 } }
#define sb4normal   {.i={ 128, 128, 255, 255 } }

#define i2zero      ((vec2i){.i={ 0, 0 } })
#define i2ones      ((vec2i){.i={ 1, 1 } })
#define i2x         ((vec2i){.i={ 1, 0 } })
#define i2y         ((vec2i){.i={ 0, 1 } })
#define b3zero      ((vec3b){.i={ 0, 0, 0 } })
#define i3zero      ((vec3i){.i={ 0, 0, 0 } })
#define i3ones      ((vec3i){.i={ 1, 1, 1 } })
#define i3x         ((vec3i){.i={ 1, 0, 0 } })
#define i3y         ((vec3i){.i={ 0, 1, 0 } })
#define i3z         ((vec3i){.i={ 0, 0, 1 } })
#define v2zero      ((vec2) {.f={ 0, 0 } })
#define v2ones      ((vec2) {.f={ 1, 1 } })
#define v2origin    ((vec2) {.f={ 0, 0 } })
#define v2x         ((vec2) {.f={ 1, 0 } })
#define v2y         ((vec2) {.f={ 0, 1 } })
#define v2right     ((vec2) {.f={ 1, 0 } })
#define v2up        ((vec2) {.f={ 0, 1 } })
#define v2left      ((vec2) {.f={-1, 0 } })
#define v2down      ((vec2) {.f={ 0,-1 } })
#define v3zero      ((vec3) {.f={ 0, 0, 0 } })
#define v3ones      ((vec3) {.f={ 1, 1, 1 } })
#define v3origin    ((vec3) {.f={ 0, 0, 0 } })
#define v3x         ((vec3) {.f={ 1, 0, 0 } })
#define v3y         ((vec3) {.f={ 0, 1, 0 } })
#define v3z         ((vec3) {.f={ 0, 0, 1 } })
#define v3right     ((vec3) {.f={ 1, 0, 0 } })
#define v3up        ((vec3) {.f={ 0, 1, 0 } })
#define v3front     ((vec3) {.f={ 0, 0, 1 } })
#define v3left      ((vec3) {.f={-1, 0, 0 } })
#define v3down      ((vec3) {.f={ 0,-1, 0 } })
#define v3back      ((vec3) {.f={ 0, 0,-1 } })
#define v4ones      ((vec4) {.f={ 1, 1, 1, 0 } })
#define v4zero      ((vec4) {.f={ 0, 0, 0, 0 } })
#define v4x         ((vec4) {.f={ 1, 0, 0, 0 } })
#define v4y         ((vec4) {.f={ 0, 1, 0, 0 } })
#define v4z         ((vec4) {.f={ 0, 0, 1, 0 } })
#define v4w         ((vec4) {.f={ 0, 0, 0, 1 } })
#define v4right     ((vec4) {.f={ 1, 0, 0, 0 } })
#define v4up        ((vec4) {.f={ 0, 1, 0, 0 } })
#define v4front     ((vec4) {.f={ 0, 0, 1, 0 } })
#define v4left      ((vec4) {.f={-1, 0, 0, 0 } })
#define v4down      ((vec4) {.f={ 0,-1, 0, 0 } })
#define v4back      ((vec4) {.f={ 0, 0,-1, 0 } })
#define p4ones      ((vec4) {.f={ 1, 1, 1, 1 } })
#define p4origin    ((vec4) {.f={ 0, 0, 0, 1 } })
#define c4black     ((vec4) {.f={ 0, 0, 0, 1 } })
#define c4red       ((vec4) {.f={ 1, 0, 0, 1 } })
#define c4green     ((vec4) {.f={ 0, 1, 0, 1 } })
#define c4blue      ((vec4) {.f={ 0, 0, 1, 1 } })
#define c4yellow    ((vec4) {.f={ 1, 1, 0, 1 } })
#define c4cyan      ((vec4) {.f={ 0, 1, 1, 1 } })
#define c4magenta   ((vec4) {.f={ 1, 0, 1, 1 } })
#define c4white     ((vec4) {.f={ 1, 1, 1, 1 } })
#define c4gray      ((vec4) {.f={.5,.5,.5, 1 } })
#define c4normal    ((vec4) {.f={.5,.5, 1, 1 } })
#define b4black     ((vec4b){.i={   0,   0,   0, 255 } })
#define b4red       ((vec4b){.i={ 255,   0,   0, 255 } })
#define b4green     ((vec4b){.i={   0, 255,   0, 255 } })
#define b4blue      ((vec4b){.i={   0,   0, 255, 255 } })
#define b4yellow    ((vec4b){.i={ 255, 255,   0, 255 } })
#define b4cyan      ((vec4b){.i={   0, 255, 255, 255 } })
#define b4magenta   ((vec4b){.i={ 255,   0, 255, 255 } })
#define b4white     ((vec4b){.i={ 255, 255, 255, 255 } })
#define b4gray      ((vec4b){.i={ 128, 128, 128, 255 } })
#define b4normal    ((vec4b){.i={ 128, 128, 255, 255 } })

#define I static inline

I vec2i   v2i(int x, int y);
I bool    i2eq(vec2i a, vec2i b);
I float   i2aspect(vec2i v);
  float   i2mag(vec2i v);
  float   i2dist(vec2i a, vec2i b);
  vec2i   i2zcurve(size_t i);
  size_t  i2zindex(vec2i v);
I vec2i   i2neg(vec2i v);
I void    i2neg_eq(vec2i* v);
I vec2i   i2add(vec2i a, vec2i b);
I void    i2add_eq(vec2i* a, vec2i b);
I vec2i   i2sub(vec2i a, vec2i b);
I void    i2sub_eq(vec2i* a, vec2i b);
I vec2i   i2mul(vec2i a, vec2i b);
I void    i2mul_eq(vec2i* a, vec2i b);
I vec2i   i2div(vec2i a, vec2i b);
I void    i2div_eq(vec2i* a, vec2i b);
I vec2i   i2scale(vec2i v, float factor);
I void    i2scale_eq(vec2i* v, float factor);
  vec2i   i2rescale(vec2i v, float length);
  vec2    i2ndc(vec2i screen_pos, vec2i screen_dimension);

I vec2    v2f(float x, float y);
I bool    v2eq(vec2 a, vec2 b);
I float   v2aspect(vec2 dim);
  bool    v2about(vec2 a, vec2 b, float epsilon);
  float   v2mag(vec2 v);
I float   v2magsq(vec2 v);
  vec2    v2norm(vec2 v);
I vec2    v2scale(vec2 v, float f);
I void    v2scale_eq(vec2* v, float f);
I vec2    v2neg(vec2 v);
I void    v2neg_eq(vec2* v);
I vec2    v2add(vec2 a, vec2 b);
I void    v2add_eq(vec2* a, vec2 b);
I vec2    v2sub(vec2 a, vec2 b);
I void    v2sub_eq(vec2* a, vec2 b);
  vec2    v2dir(vec2 dst, vec2 src);
  float   v2dist(vec2 P, vec2 Q);
I float   v2distsq(vec2 P, vec2 Q);
I vec2    v2mid(vec2 P, vec2 Q);
  vec2    v2rescale(vec2 v, float length);
  void    v2rescale_eq(vec2* v, float length);
  vec2    v2limit(vec2 v, float max_length);
  vec2    v2clamp(vec2 v, float min_len, float max_len);
I float   v2dot(vec2 a, vec2 b);
I vec2    v2mul(vec2 a, vec2 b);
I void    v2mul_eq(vec2* a, vec2 b);
I vec2    v2div(vec2 a, vec2 b);
I void    v2div_eq(vec2* a, vec2 b);
I float   v2cross(vec2 a, vec2 b);
I vec2    v2perp(vec2 v);
I void    v2perp_eq(vec2* v);
  vec2    v2rand(float radius);
  vec2    v2rand_shell(float inner_radius, float outer_radius);
  vec2    v2rand_dir(void);
  vec2    v2rand_box(void);
  vec2    v2reflect(vec2 v, vec2 mirror);
  float   v2angle(vec2 a, vec2 b);
  vec2    v2heading(float theta);
  vec2    v2rot(vec2 v, float theta);
I vec2    v2lerp(vec2 P, vec2 Q, float t);
  vec2    v2towards(vec2 P, vec2 Q, float max);
  vec2    v2ndc(vec2 screen_pos, vec2i screen_dimension);
  float   v2line_dist(vec2 L, vec2 v, vec2 P);
  float   v2line_closest(vec2 L, vec2 v, vec2 P, vec2* R_out);
  bool    v2line_line(vec2 L, vec2 v, vec2 Q, vec2 u, float* tout, float* sout);
  bool    v2ray_line(vec2 R, vec2 v, vec2 L, vec2 u, float* t_out);
  bool    v2ray_ray(vec2 R, vec2 v, vec2 Q, vec2 u, float* t_out, float* s_out);
  bool    v2ray_seg(vec2 R, vec2 v, vec2 S1, vec2 S2, float* t_out);
  bool    v2seg_seg(vec2 S1, vec2 S2, vec2 Q1, vec2 Q2, vec2* out);
  bool    v2in_rect_aa(vec2 point, vec2 top_left, vec2 bottom_right);
  bool    v2in_square_aa(vec2 point, vec2 square_center, float radius);

I vec3    v3f(float x, float y, float z);
I bool    v3eq(vec3 a, vec3 b);
  bool    v3about(vec3 a, vec3 b, float epsilon);
  float   v3mag(vec3 v);
I float   v3magsq(vec3 v);
  vec3    v3norm(vec3 v);
I vec3    v3neg(vec3 v);
I void    v3neg_eq(vec3* v);
I vec3    v3add(vec3 a, vec3 b);
I void    v3add_eq(vec3* a, vec3 b);
I vec3    v3sub(vec3 a, vec3 b);
I void    v3sub_eq(vec3* a, vec3 b);
  vec3    v3dir(vec3 dst, vec3 src);
  float   v3dist(vec3 P, vec3 Q);
I float   v3distsq(vec3 P, vec3 Q);
I vec3    v3mid(vec3 P, vec3 Q);
I vec3    v3scale(vec3 v, float f);
I void    v3scale_eq(vec3* v, float f);
  vec3    v3rescale(vec3 v, float length);
  vec3    v3limit(vec3 v, float max_length);
  vec3    v3clamp(vec3 v, float min_len, float max_len);
I float   v3dot(vec3 a, vec3 b);
I vec3    v3mul(vec3 a, vec3 b);
I void    v3mul_eq(vec3* a, vec3 b);
I vec3    v3div(vec3 a, vec3 b);
I void    v3div_eq(vec3* a, vec3 b);
I vec3    v3cross(vec3 a, vec3 b);
  vec3    v3perp(vec3 v);
I void    v3perp_eq(vec3* v);
  vec3    v3rand(float radius);
  vec3    v3rand_dumb(float radius);
  vec3    v3rand_shell(float inner_radius, float outer_radius);
  vec3    v3rand_dir(void);
  vec3    v3rand_box(void);
  vec3    v3rand_cone(float max_angle);
  vec3    v3reflect(vec3 v, vec3 n_mirror);
  float   v3angle(vec3 a, vec3 b);
I vec3    v3lerp(vec3 P, vec3 Q, float t);
  vec3    v3towards(vec3 P, vec3 Q, float max);
  vec2    v3oct(vec3 v);
  vec3    v3oct_decode(vec2 v);
  float   v3line_dist(vec3 L, vec3 v, vec3 P);
  bool    v3line_plane(vec3 L, vec3 v, vec3 P, vec3 n, float* t_out);
  bool    v3ray_plane(vec3 R, vec3 v, vec3 P, vec3 n, float* t_out);

float c4lum(color4 c);

byte b4lum(color4b c);

////////////////////////////////////////////////////////////////////////////////
// Inline implementations
////////////////////////////////////////////////////////////////////////////////

I vec2i v2i(int x, int y) {
  return (vec2i) { .i = { x, y } };
}

I bool i2eq(vec2i a, vec2i b) {
  return a.x == b.x && a.y == b.y;
}

I float i2aspect(vec2i v) {
  return (float)v.w / (float)v.h;
}

I vec2i i2neg(vec2i v) {
  return v2i(-v.x, -v.y);
}

I void i2neg_eq(vec2i* a) {
  *a = v2i(-a->x, -a->y);
}

I vec2i i2add(vec2i a, vec2i b) {
  return v2i(a.x + b.x, a.y + b.y);
}

I void i2add_eq(vec2i* a, vec2i b) {
  *a = v2i(a->x + b.x, a->y + b.y);
}

I vec2i i2sub(vec2i a, vec2i b) {
  return v2i(a.x - b.x, a.y - b.y);
}

I void i2sub_eq(vec2i* a, vec2i b) {
  *a = v2i(a->x - b.x, a->y - b.y);
}

I vec2i i2mul(vec2i a, vec2i b) {
  return v2i(a.x * b.x, a.y * b.y);
}

I void i2mul_eq(vec2i* a, vec2i b) {
  *a = v2i(a->x * b.x, a->y * b.y);
}

I vec2i i2div(vec2i a, vec2i b) {
  return v2i(a.x / b.x, a.y / b.y);
}

I void i2div_eq(vec2i* a, vec2i b) {
  *a = v2i(a->x / b.x, a->y / b.y);
}

I vec2i i2scale(vec2i v, float factor) {
  return v2i( (int)((float)v.x * factor), (int)((float)v.y * factor) );
}

I void i2scale_eq(vec2i* v, float factor) {
  *v = v2i((int)((float)v->x * factor), (int)((float)v->y * factor));
}

////////////////////////////////////////////////////////////////////////////////

I vec2 v2f(float x, float y) {
  return (vec2) { .f = { x, y } };
}

I bool v2eq(vec2 a, vec2 b) {
  return a.x == b.x && a.y == b.y;
}

I float v2aspect(vec2 dim) {
  return dim.w / dim.h;
}

I float v2magsq(vec2 v) {
  return v.x * v.x + v.y * v.y;
}

I vec2 v2scale(vec2 v, float f) {
  return v2f(v.x * f, v.y * f);
}

I void v2scale_eq(vec2* v, float f) {
  *v = v2f(v->x * f, v->y * f);
}

I vec2 v2neg(vec2 v) {
  return v2f(-v.x, -v.y);
}

I void v2neg_eq(vec2* a) {
  *a = v2f(-a->x, -a->y);
}

I vec2 v2add(vec2 a, vec2 b) {
  return v2f(a.x + b.x, a.y + b.y);
}

I void v2add_eq(vec2* a, vec2 b) {
  *a = v2f(a->x + b.x, a->y + b.y);
}

I vec2 v2sub(vec2 a, vec2 b) {
  return v2f(a.x - b.x, a.y - b.y);
}

I void v2sub_eq(vec2* a, vec2 b) {
  *a = v2f(a->x - b.x, a->y - b.y);
}

I float v2distsq(vec2 P, vec2 Q) {
  return v2magsq(v2sub(Q, P));
}

I vec2 v2mid(vec2 P, vec2 Q) {
  return v2scale(v2add(P, Q), 0.5f);
}

I float v2dot(vec2 a, vec2 b) {
  return a.x * b.x + a.y * b.y;
}

I vec2 v2mul(vec2 a, vec2 b) {
  return v2f(a.x * b.x, a.y * b.y);
}

I void v2mul_eq(vec2* a, vec2 b) {
  *a = v2f(a->x * b.x, a->y * b.y);
}

I vec2 v2div(vec2 a, vec2 b) {
  return v2f(a.x / b.x, a.y / b.y);
}

I void v2div_eq(vec2* a, vec2 b) {
  *a = v2f(a->x / b.x, a->y / b.y);
}

I float v2cross(vec2 a, vec2 b) {
  return a.x * b.y - a.y * b.x;
}

I vec2 v2perp(vec2 v) {
  return v2f(-v.y, v.x);
}

I void v2perp_eq(vec2* v) {
  *v = v2f(-v->y, v->x);
}

I vec2 v2lerp(vec2 P, vec2 Q, float t) {
  vec2 v = v2scale(v2sub(Q, P), t);
  return v2add(P, v);
}

////////////////////////////////////////////////////////////////////////////////

I vec3 v3f(float x, float y, float z) {
  return (vec3) { .f = { x, y, z } };
}

I bool v3eq(vec3 a, vec3 b) {
  return a.x == b.x && a.y == b.y && a.z == b.z;
}

I float v3magsq(vec3 v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}

I vec3 v3neg(vec3 v) {
  return v3f(-v.x, -v.y, -v.z);
}

I void v3neg_eq(vec3* a) {
  *a = v3f(-a->x, -a->y, -a->z);
}

I vec3 v3add(vec3 a, vec3 b) {
  return v3f(a.x + b.x, a.y + b.y, a.z + b.z);
}

I void v3add_eq(vec3* a, vec3 b) {
  *a = v3f(a->x + b.x, a->y + b.y, a->z + b.z);
}

I vec3 v3sub(vec3 a, vec3 b) {
  return v3f(a.x - b.x, a.y - b.y, a.z - b.z);
}

I void v3sub_eq(vec3* a, vec3 b) {
  *a = v3f(a->x - b.x, a->y - b.y, a->z - b.z);
}

I float v3distsq(vec3 P, vec3 Q) {
  return v3magsq(v3sub(P, Q));
}

I vec3 v3mid(vec3 P, vec3 Q) {
  return v3scale(v3add(P, Q), 0.5f);
}

I vec3 v3scale(vec3 v, float f) {
  return v3f(v.x * f, v.y * f, v.z * f);
}

I void v3scale_eq(vec3* v, float f) {
  *v = v3f(v->x * f, v->y * f, v->z * f);
}

I float v3dot(vec3 a, vec3 b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

I vec3 v3mul(vec3 a, vec3 b) {
  return v3f(a.x * b.x, a.y * b.y, a.z * b.z);
}

I void v3mul_eq(vec3* a, vec3 b) {
  *a = v3f(a->x * b.x, a->y * b.y, a->z * b.z);
}

I vec3 v3div(vec3 a, vec3 b) {
  return v3f(a.x / b.x, a.y / b.y, a.z / b.z);
}

I void v3div_eq(vec3* a, vec3 b) {
  *a = v3f(a->x / b.x, a->y / b.y, a->z / b.z);
}

I vec3 v3cross(vec3 a, vec3 b) {
  return v3f(
    a.y * b.z - a.z * b.y,
    a.z * b.x - a.x * b.z,
    a.x * b.y - a.y * b.x
  );
}

I void v3perp_eq(vec3* v) {
  *v = v3perp(*v);
}

I vec3 v3lerp(vec3 P, vec3 Q, float t) {
  vec3 v = v3scale(v3sub(Q, P), t);
  return v3add(P, v);
}

////////////////////////////////////////////////////////////////////////////////
// Vector type conversion shorthands
////////////////////////////////////////////////////////////////////////////////

// Construct from individual components

I vec3b v3b(byte r, byte g, byte b) {
  return (vec3b) { .i = { r, g, b } };
}

I vec4b v4b(byte r, byte g, byte b, byte a) {
  return (vec4b) { .i = { r, g, b, a } };
}

I vec4b v34b(vec3b rgb, byte a) {
  return v4b(rgb.r, rgb.g, rgb.b, a);
}

I vec3i v3i(int x, int y, int z) {
  return (vec3i) { .i = { x, y, z } };
}

I vec4 v4f(float x, float y, float z, float w) {
  return (vec4) { .f = { x, y, z, w } };
}

// Convert dimensions with default new values where applicable

I vec3b b13(byte b) {
  return (vec3b) { .i = { b, b, b } };
}

I vec4b b14(byte b) {
  return (vec4b) { .i = { b, b, b, b } };
}

I vec4b b34(vec3b v) {
  return v4b(v.r, v.g, v.b, 255);
}

I vec2i i12(int i) {
  return (vec2i) { .i = { i, i } };
}

I vec3i i13(int i) {
  return (vec3i) { .i = { i, i, i } };
}

I vec3i i23(vec2i v) {
  return v3i(v.x, v.y, 0);
}

I vec2 v12(float f) {
  return (vec2) { .f = { f, f } };
}

I vec3 v13(float f) {
  return (vec3) { .f = { f, f, f } };
}

I vec4 v14(float f) {
  return (vec4) { .f = { f, f, f, f } };
}

I vec3 v23(vec2 v) {
  return v3f(v.x, v.y, 0);
}

I vec4 v24(vec2 v) {
  return v4f(v.x, v.y, 0, 0);
}

I vec4 p24(vec2 v) {
  return v4f(v.x, v.y, 0, 1);
}

I vec4 v34(vec3 v) {
  return v4f(v.x, v.y, v.z, 0);
}

I vec4 p34(vec3 p) {
  return v4f(p.x, p.y, p.z, 1);
}

// Convert dimensions while flipping from xz coords to xy

I vec3 v23xz(vec2 v) {
  return v3f(v.x, 0.f, v.y);
}

I vec3 v23xzf(vec2 v, float y) {
  return v3f(v.x, y, v.y);
}

I vec4 v24xz(vec2 v) {
  return v4f(v.x, 0.f, v.y, 0.f);
}

I vec4 v24xzf(vec2 v, float y) {
  return v4f(v.x, y, v.y, 0.f);
}

I vec4 p24xz(vec2 v) {
  return v4f(v.x, 0.f, v.y, 1.f);
}

I vec4 p24xzf(vec2 v, float y) {
  return v4f(v.x, y, v.y, 1.f);
}

I vec2 v32xz(vec3 v) {
  return v2f(v.x, v.z);
}

I vec2 v42xz(vec4 v) {
  return v2f(v.x, v.z);
}

// Increase dimensions and provide new component values

I vec3 v23f(vec2 v, float z) {
  return v3f(v.x, v.y, z);
}

I vec4 v24f(vec2 v, float z, float w) {
  return v4f(v.x, v.y, z, w);
}

I vec4 p24f(vec2 v, float z) {
  return v4f(v.x, v.y, z, 1);
}

I vec4 v34f(vec3 v, float w) {
  return v4f(v.x, v.y, v.z, w);
}

I vec4 v24v(vec2 xy, vec2 zw) {
  return v4f(xy.x, xy.y, zw.x, zw.y);
}

// Convert between vector types

I vec2i v2if(float x, float y) {
  return v2i(
    (int)x - (x < 0),
    (int)y - (y < 0)
  );
}

I vec2i v2iv(vec2 v) {
  return v2if(v.x, v.y);
}

I vec2 v2vi(vec2i v) {
  return v2f((float)v.x, (float)v.y);
}

I vec3i v3iv(vec3 v) {
  return v3i((int)v.x, (int)v.y, (int)v.z);
}

I vec3 v3vi(vec3i v) {
  return v3f((float)v.x, (float)v.y, (float)v.z);
}

I vec3 v3vb(vec3b v) {
  return v3f((float)v.x, (float)v.y, (float)v.z);
}

I vec3b v3bv(vec3 v) {
  return v3b((byte)v.x, (byte)v.y, (byte)v.z);
}

I vec3 v3vc(vec3b c) {
  return v3f((float)c.r / 255.f, (float)c.g / 255.f, (float)c.b / 255.f);
}

I vec3b v3cv(vec3 c) {
  return v3b((byte)(c.r * 255.f), (byte)(c.g * 255.f), (byte)(c.b * 255.f));
}

I vec4 v4vc(vec4b c) {
  return v4f
  ( (float)c.r / 255.f
  , (float)c.g / 255.f
  , (float)c.b / 255.f
  , (float)c.a / 255.f
  );
}

I vec4b v4cv(vec4 c) {
  return v4b
  ( (byte)(c.r * 255.f)
  , (byte)(c.g * 255.f)
  , (byte)(c.b * 255.f)
  , (byte)(c.a * 255.f)
  );
}

#undef I

////////////////////////////////////////////////////////////////////////////////
// Add vector types to the string formatter
////////////////////////////////////////////////////////////////////////////////
#include "str_format.h"

#endif
