// Test-only PNG decoder: stb_image v2.30, pinned upstream commit
// 013ac3beddff3dbffafd5177e7972067cd2b5083. License in stb_image.h.
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_SIMD
#define STBI_NO_THREAD_LOCALS
#include "stb_image.h"
