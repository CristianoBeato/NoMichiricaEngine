
#pragma once

struct alignas(16) LightData_t
{ 
    uint32_t    uCastShadows;      // 1 if light cast Shadows
    uint32_t    uTwoSided;         // 1 if area light are two sided
    uint32_t    padding[2];
    crVector4   uPositionAndRange;     // xyz = world pos, w = range
    crVector4   uDirectionAndType;     // xyz = forward dir, w = float(type)
    crVector4   uColorAndIntensity;    // xyz = linear RGB, w = intensity
    crVector4   uExtraParams;          // x = cos(inner), y = cos(outer), z = width, w = height
};

class crRenderWorldLight : public crLight
{
public:
    crRenderWorldLight( void );
    ~crRenderWorldLight( void );
  
private:
    uint32_t    m_lightID;
    LightData_t m_properties;
};