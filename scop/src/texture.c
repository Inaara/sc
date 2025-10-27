#include "texture.h"
#include "scop.h"

#pragma pack(push, 1)
typedef struct {
    unsigned short type;
    unsigned int size;
    unsigned short reserved1, reserved2;
    unsigned int offset;
} BMPHeader;

typedef struct {
    unsigned int size;
    int width, height;
    unsigned short planes, bits_per_pixel;
    unsigned int compression, image_size;
    int x_ppm, y_ppm;
    unsigned int colors_used, important_colors;
} BMPInfoHeader;
#pragma pack(pop)

unsigned int load_bmp_texture(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Warning: Cannot load %s\n", filename);
        return 0;
    }
    
    BMPHeader header;
    BMPInfoHeader info;
    fread(&header, sizeof(BMPHeader), 1, file);
    fread(&info, sizeof(BMPInfoHeader), 1, file);
    
    if (header.type != 0x4D42 || info.bits_per_pixel != 24) {
        fclose(file);
        return 0;
    }
    
    int width = info.width;
    int height = info.height;
    int row_size = ((width * 3 + 3) / 4) * 4;
    
    unsigned char* data = malloc(row_size * height);
    fseek(file, header.offset, SEEK_SET);
    fread(data, 1, row_size * height, file);
    fclose(file);
    
    unsigned char* rgb = malloc(width * height * 3);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int src = y * row_size + x * 3;
            int dst = ((height - 1 - y) * width + x) * 3;
            rgb[dst] = data[src + 2];
            rgb[dst + 1] = data[src + 1];
            rgb[dst + 2] = data[src];
        }
    }
    free(data);
    
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, rgb);
    free(rgb);
    
    printf("Loaded texture: %s\n", filename);
    return texture;
}