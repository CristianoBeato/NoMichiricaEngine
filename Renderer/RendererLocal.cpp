
#include "RendererLocal.hpp"


crRendererLocal::crRendererLocal(/* args */)
{
}

crRendererLocal::~crRendererLocal()
{
}

void crRendererLocal::StartUp(void)
{

    /// 
    auto renderContext = crVkContext::Get();

    renderContext->Create();

}
