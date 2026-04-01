#pragma once
#include <cstdint>
typedef struct
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
} RGBA;

#define MAGIC 0xABCD

/*#define RGBA_TO_COLOR(rgba) ( \
    ((uint32_t)((rgba.a) ? ((rgba.r) / (rgba.a)) : 0) << 16) | \
    ((uint32_t)((rgba.a) ? ((rgba.g) / (rgba.a)) : 0) << 8) | \
    ((uint32_t)((rgba.a) ? ((rgba.b) / (rgba.a)) : 0)) \
)*/
/*inline uint32_t RGBA_TO_COLOR(const RGBA& rgba) {
    uint8_t r = (uint16_t(rgba.r) * rgba.a) / 255;
    uint8_t g = (uint16_t(rgba.g) * rgba.a) / 255;
    uint8_t b = (uint16_t(rgba.b) * rgba.a) / 255;
    return ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
}*/
inline uint32_t RGBA_TO_COLOR(const RGBA& rgba) {
    if (rgba.a == 255) return ((uint32_t)rgba.r << 16) | ((uint32_t)rgba.g << 8) | rgba.b;
    if (rgba.a == 0)   return 0;
    uint8_t r = (uint16_t(rgba.r) * rgba.a + 127) / 255;
    uint8_t g = (uint16_t(rgba.g) * rgba.a + 127) / 255;
    uint8_t b = (uint16_t(rgba.b) * rgba.a + 127) / 255;
    return ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
}

// PC to controller
#define PC_CTRL_TEST_CON 0
#define PC_CTRL_UPDATE_LED_STRIPS 2
#define PC_CTRL_UPDATE_COLOR 4

//Controller to PC
#define CTRL_PC_READY 1
#define CTRL_PC_ERROR 3

/*
Adress 0 = LedCount
    unsigned char id;
    unsigned char pin;
    unsigned char nameLen
    const char* name;
    unsigned short ledCount;
    unsigned char animationId;
    unsigned char animationSpeed;
    bool power;
    uint32_t color;
    char ledType;



*/
