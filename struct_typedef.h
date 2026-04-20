#ifndef STRUCT_TYPEDEF_H
#define STRUCT_TYPEDEF_H


typedef signed char int8_t;
typedef signed short int int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

/* exact-width unsigned integer types */
typedef unsigned char uint8_t;
typedef unsigned short int uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char bool_t;
typedef float fp32;
typedef double fp64;


typedef union
{
    double d;
    uint8_t data[8];
}d32_to_u8_u;


typedef union
{
    float d;
    uint8_t data[4];
} f32_to_u8_u;


typedef union
{
    int d;
    uint8_t data[4];
} i32_to_u8_u;


typedef union
{
    int16_t d;
    uint8_t data[2];
} i16_to_u8_u;





#endif



