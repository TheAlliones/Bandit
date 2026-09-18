#ifndef BASE_H
#define BASE_H	

#include <stdint.h>
#include <stdio.h> // IWYU pragma: keep

#define DEBUG_PRINT printf("Debug at line %d in file %s\n",__LINE__,__FILE__); 

typedef int8_t      int8;
typedef int16_t    int16;
typedef int32_t    int32;
typedef int64_t    int64;

typedef uint8_t    uint8;
typedef uint16_t  uint16;
typedef uint32_t  uint32;
typedef uint64_t  uint64;

typedef uint8	   bool8;
typedef uint16    bool16;
typedef uint32    bool32;

typedef uint32 Color;


#define false 0
#define true 1

#define EPSILON 0.0000001
#define PI 3.14159265359f

#define KiB(n) ((uint64)(n) << 10)
#define MiB(n) ((uint64)(n) << 20)
#define GiB(n) ((uint64)(n) << 30)

#define MAX(a,b) (((a) > (b)) ? (a) : (b))
#define MIN(a,b) (((a) < (b)) ? (a) : (b))

#define SQR(a) ((a)*(a))

#define RGBA(r, g, b, a) \
    ((((Color)(r) & 0xFFu) << 24) | \
     (((Color)(g) & 0xFFu) << 16) | \
     (((Color)(b) & 0xFFu) <<  8) | \
     (((Color)(a) & 0xFFu) <<  0)) 

#define RGBA_R(c) (((Color)(c) >> 24) & 0xFFu)
#define RGBA_G(c) (((Color)(c) >> 16) & 0xFFu)
#define RGBA_B(c) (((Color)(c) >>  8) & 0xFFu)
#define RGBA_A(c) (((Color)(c) >>  0) & 0xFFu)
#endif /* BASE	*/
