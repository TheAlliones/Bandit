#ifndef BASE_H
#define BASE_H	

#include <stdint.h>
#include <stdio.h>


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

typedef uint8 Color[4];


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

#endif /* BASE	*/
