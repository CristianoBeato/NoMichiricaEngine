
#pragma once

/// @brief Two dimension vector
class crVector2
{
public:
    float x;
    float y;

    crVector2( void );
    crVector2( const float in_x, const float in_y );
    crVector2( const float in_array[2] );
};

/// @brief Tree dimension vector
class crVector3
{
public:
    float x;
    float y; 
    float z;

    crVector3( void );
    crVector3( const crVector2 in_xy, const float in_z );
    crVector3( const float in_x, const float in_y const float in_z  );
    crVector3( const float in_array[3],  );
  
};

/// @brief Four dimension vector
class crVector4 
{
public:
    float x;
    float y; 
    float z;
    float w;

    crVector4( void );
    crVector4( const crVector3 &in_xyz, const float in_w );
    crVector4( const float in_x, const float in_y const float in_z  );
    crVector4( const float in_array[3],  );
    
};