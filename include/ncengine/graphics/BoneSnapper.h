/**
 * @file BoneSnapper.h
 * @copyright Jaremie Romer and McCallister Romer 2027
 */
#pragma once

#include "ncengine/ecs/Entity.h"

#include <string>

namespace nc
{
struct BoneSnapper
{
        std::string boneName = std::string{};
        Entity target = Entity::Null();
};
} // namespace nc