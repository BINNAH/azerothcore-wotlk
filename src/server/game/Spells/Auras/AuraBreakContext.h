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

#ifndef ACORE_AURA_BREAK_CONTEXT_H
#define ACORE_AURA_BREAK_CONTEXT_H

#include "Define.h"

class AuraApplication;
class SpellInfo;
class Unit;

// Available to synchronous OnAuraRemove observers only. Nested damage and
// unrelated removals must never inherit the hit that broke a different aura.
class AuraBreakContext
{
public:
    enum class Cause { Hit, Dispel, Replaced };

    AuraBreakContext(Unit const* target, Unit const* source, SpellInfo const* spell, uint32 amount,
        AuraApplication const* application = nullptr, Cause cause = Cause::Hit)
        : Source(source), Spell(spell), Amount(amount), Reason(cause), _target(target),
          _application(application), _previous(_current)
    {
        _current = this;
    }

    ~AuraBreakContext() { _current = _previous; }
    AuraBreakContext(AuraBreakContext const&) = delete;
    AuraBreakContext& operator=(AuraBreakContext const&) = delete;

    static AuraBreakContext const* For(AuraApplication const* application)
    {
        return _current && _current->_application == application ? _current : nullptr;
    }

    static AuraBreakContext* Pending(Unit const* target)
    {
        return _current && _current->Reason == Cause::Hit && !_current->_application &&
            _current->_target == target ? _current : nullptr;
    }

    void SetApplication(AuraApplication const* application) { _application = application; }

    Unit const* const Source;
    SpellInfo const* const Spell;
    uint32 const Amount;
    Cause const Reason;

private:
    Unit const* const _target;
    AuraApplication const* _application;
    AuraBreakContext* const _previous;
    inline static thread_local AuraBreakContext* _current = nullptr;
};

#endif
