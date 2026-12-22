#pragma once

#include "CoreModule.hpp"

#include <array>

BEGIN_NAMESPACE_CORE

// ---------------- ATTRIBUTES ---------------- //
/**
 *  Description : Describe a GPU resource properties, like it's binding frequency, memory access for buffer, etc...
 *
 */

struct AttributeArg
{
    enum class Type : uint8_t { None, Bool, Int, Float, StringHash };

    Type type = Type::None;
    union
    {
        bool b;
        int32_t i = 0;
        float f;
        uint32_t stringHash;
    };
};

struct RawAttribute
{
    uint32_t                        nameHash = 0;
    uint8_t                         argCount = 0;
    std::array<AttributeArg, 4>     args{};
};


END_NAMESPACE_CORE

