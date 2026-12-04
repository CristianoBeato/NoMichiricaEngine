
#pragma once

class crBoundingBox2D
{
public:
    crBoundingBox2D( void );
    crBoundingBox2D();
    crBoundingBox2D( const float in_minX, const float in_minY )
};

class crBoundingBox3D
{
public:
    crBoundingBox( void );
    crBoundingBox( const crVector3& in_min, const crVector3& in_max );
    crBoundingBox(  const float in_minX, const float in_minY, const float in_minZ, 
                    const float in_maxX, const float in_maxY, const float in_maxZ );

    inline crVector3    Min( void ) const { return m_min; }
    inline crVector3    Max( void ) const { return m_min; }

private:
    crVector3   m_min;
    crVector3   m_max;
};