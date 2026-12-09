
#pragma once

//#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>

/// 
extern const VkAllocationCallbacks* k_allocationCallbacks;

#include "Utils.hpp"
#include "Device.hpp"
#include "Context.hpp"
#include "SyncsPrimitives.hpp"
#include "Memory.hpp"
#include "Image.hpp"
#include "Buffer.hpp"
#include "CommandQueue.hpp"
#include "CommandBuffer.hpp"
#include "SwapChain.hpp"