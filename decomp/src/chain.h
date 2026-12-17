// A run of guest calls, one after another, each set up from what the routine keeps (its s-registers, its frame): the
// shape of routines that are mostly calls to the vector helpers. Resumable: after a stop at one of the calls the
// routine runs on from the step after the one whose return address it is (call.from).
#pragma once

#include "dc/decomp/guest.h"

#include <cstddef>
#include <cstdint>

namespace dc::game
{
    struct Step
    {
        uint32_t callee, site;               // jal callee, its return address
        void (*setup)(const decomp::Call &); // the arguments (and what the previous call's results go to)
    };

    // Runs the steps from the first (from 0) or from the one after `from`'s. False: the thread left.
    template <size_t N>
    bool chain(const decomp::Call &call, const Step (&steps)[N], uint32_t from)
    {
        size_t i = 0;
        if (from)
        {
            while (i < N && steps[i].site != from)
                ++i;
            ++i;
        }
        for (; i < N; ++i)
        {
            steps[i].setup(call);
            if (call.callGuest(8, steps[i].callee, steps[i].site))
                return false;
        }
        return true;
    }
}
