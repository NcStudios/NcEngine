/**
 * @file TaskFwd.h
 * @copyright Jaremie Romer and McCallister Romer 2027
 */
#pragma once

#include <cstdint>

namespace nc::task
{
template <class Phase>
class TaskGraph;

class AsyncDispatcher;
struct UpdatePhase;
struct RenderPhase;
using UpdateTasks = TaskGraph<UpdatePhase>;
using RenderTasks = TaskGraph<RenderPhase>;
} // namespace nc::task
