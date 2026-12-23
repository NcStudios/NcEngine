#pragma once

#include <string>

namespace nc::ui::editor
{
struct EditorStatusCode
{
        bool success = false;
        std::string message = "";
};
} // namespace nc::ui::editor