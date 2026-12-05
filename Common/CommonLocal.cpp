
#include "Common/Common.hpp"
#include "CommonLocal.hpp"

/*
=====================================
crCommon::Get
=====================================
*/
crCommon *crCommon::Get(void)
{
    static crCommonLocal gCommonLocal = crCommonLocal();
    return &gCommonLocal;
}

/*
=====================================
crCommonLocal::crCommonLocal
=====================================
*/
crCommonLocal::crCommonLocal( void )
{
}

/*
=====================================
crCommonLocal::~crCommonLocal
=====================================
*/
crCommonLocal::~crCommonLocal( void )
{
}

/*
=====================================
crCommonLocal::StartUp
=====================================
*/
void crCommonLocal::StartUp(void)
{
}

/*
=====================================
crCommonLocal::ShutDown
=====================================
*/
void crCommonLocal::ShutDown(void)
{
}

/*
=====================================
crCommonLocal::Frame
=====================================
*/
void crCommonLocal::Frame(void)
{
}

/*
=====================================
crCommonLocal::VPrintf
=====================================
*/
void crCommonLocal::VPrintf(const char *in_format, va_list in_args)
{
}

/*
=====================================
crCommonLocal::VDPrintf
=====================================
*/
void crCommonLocal::VDPrintf(const char *in_format, va_list in_args)
{
}

/*
=====================================
crCommonLocal::VError
=====================================
*/
void crCommonLocal::VError(const int in_code, const char *in_format, va_list in_args)
{
}
