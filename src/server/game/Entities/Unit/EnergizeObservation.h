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

#ifndef AC_ENERGIZE_OBSERVATION_H
#define AC_ENERGIZE_OBSERVATION_H

#include "Define.h"
#include <atomic>

class Unit;

namespace EnergizeObservation
{
    using Sink = void (*)(Unit*, Unit*, uint32, int32, int32);
    inline std::atomic<Sink> Observer{nullptr};

    inline void Mana(Unit* caster, Unit* target, uint32 spell, int32 amount, int32 gain)
    {
        if (auto sink = Observer.load(std::memory_order_relaxed))
            sink(caster, target, spell, amount, gain);
    }
}

#endif
