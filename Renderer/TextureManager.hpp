
#pragma once

using TextureHandle_t = uint32_t; 
inline constexpr uint32_t TEXTURE_INVALID_HANDLE = 0xFFFFFFFF;

enum TextureType_t : uint8_t
{
    TEXTURE_NONE,
    TEXTURE_1D ,
    TEXTURE_2D,
    TEXTURE_2D_ARRAY,
    TEXTURE_3D,
    TEXTURE_CUBEMAP,
    TEXTURE_CUBEMAP_ARRAY,
    TEXTURE_TYPE_COUNT
};

enum TextureFormat_t : uint8_t
{
    FORMAT_NONE = 0,

    // nom compressed 
    FORMAT_RED8U,       // 8  bits unsigned 1 component ( red only ) ( Suport sRGB )
    FORMAT_RED16U,      // 16 bits unsigned 1 component ( red only ) 
    FORMAT_RG8U,        // 8  bits unsigned 2 components ( red green ) ( Suport sRGB )
    FORMAT_RG16U,       // 16 bits unsigned 2 components ( red green ) 
    FORMAT_RGBA8U,      // 8  bits unsigned 4 components ( RGB + Alpha ) ( Suport sRGB )
    FORMAT_RGBA16U,     // 16 bits unsigned 4 components ( RGB + Alpha )
    FORMAT_RGBA16F,     // 16 bits half float 4 components ( RGB + Alpha )
    FORMAT_RGBA32U,     // 32 bits unsigned 4 components ( RGB + Alpha )
    FORMAT_RGBA32F,     // 32 bits true float 4 components ( RGB + Alpha )

    // compressed 
    FORMAT_BC1,         // 4 bits per pixel (bpp), 4×4 block, RGB (no Alpha), 6:1 compression ratio ( DXT1 ) ( Suport sRGB )
    FORMAT_BC3,         // 8 bits per pixel (bpp), 4×4 block, RGBA, high quality Alpha (interpolated) ( DXT5 ) ( Suport sRGB )
    FORMAT_BC5,         // 8 bits per pixel (bpp), 4×4 block, 2 components ( RG ), ideal for Normal Maps ( RGTC2 ) 
    FORMAT_BC7,         // 8 bits per pixel (bpp), 4×4 block, high quality RGBA, reduces artifacts in gradients ( BPTC ) ( Suport sRGB )
    FORMAT_BC6H,        // 8 bits per pixel (bpp), 4×4 block, RGB Half Float ( HDR support )
    FORMAT_ETC2,        // 8 bits per pixel (bpp), 4×4 block, 4 components ( RGBA ) ( Suport sRGB )
    FORMAT_EAC,         // 8 bits per pixel (bpp), 4×4 block, 2 components ( RG ), high precision (11 bits per channel)
};

enum TextureFlags_t : uint8_t
{
    TEXTURE_FLAGS_SRGB = 1,
};

class crTextureResouce;
class crTextureManager
{
public:
    crTextureManager( void );
    ~crTextureManager( void );

    

private:

};
