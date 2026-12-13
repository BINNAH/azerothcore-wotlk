/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef AC_COMBAT_OBSERVATION_H
#define AC_COMBAT_OBSERVATION_H

#include "Define.h"
#include <atomic>

class Spell;
class Unit;
class SpellInfo;

// Synchronous observations for the simulator. The spell identity is opaque outside this call.
namespace CombatObservation
{
    using Sink = void (*)(char const*, Spell const*, Unit*, Unit*, SpellInfo const*, int32, int32, int32);
    inline std::atomic<Sink> Observer{nullptr};

    inline void Emit(char const* event, Spell const* spell, Unit* actor = nullptr, Unit* target = nullptr,
                     SpellInfo const* info = nullptr, int32 a = 0, int32 b = 0, int32 c = 0)
    {
        if (auto sink = Observer.load(std::memory_order_relaxed))
            sink(event, spell, actor, target, info, a, b, c);
    }
}

#endif
