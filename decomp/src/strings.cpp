// The game's string routines: StrCmp (names up to "__"), search_tree (a NAME_TREE by name).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    // int StrCmp(char *a, char *b): 1 when the names are the same up to their ends or to "__" (what follows is a
    // suffix StrCmp ignores), else 0. Three loops, each with its checkpoint, in the original's registers so the thread
    // can run on at any of their heads (`from`): a2/t0 the first name's pointer and length, a3/t1 the second's, then
    // a0/a1 the pointers and a2 the index comparing them; v0 the character read (v1 '_').
    DC_FUNCTION(0x1285f0, "StrCmp__FPcPc", int, StrCmp, (Pointer<char> a0, Pointer<char> a1))
    {
        Pointer<char> text = a0;
        Pointer<char> text2 = a1;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            int n = *text;
            if (!n)
                break;
            loopTurned();
            if (int8_t(n) == 95 && text[1] == 95)
                break;
            i++;
            text++;
        }
        for (;;)
        {
            int n = *text2;
            if (!n)
                break;
            loopTurned();
            if (int8_t(n) == 95 && text2[1] == 95)
                break;
            i2++;
            text2++;
        }
        if (i != i2)
            return 0;
        for (int i3 = 0; turn(i3 < i); i3++)
        {
            if (*a0 != *a1)
                return 0;
            a0++;
            a1++;
        }
        return 1;
    }

    DC_FUNCTION(0x13eef0, "search_tree__FP9NAME_TREEPc", Pointer<NameTree>, search_tree, (Pointer<NameTree> nameTree, Pointer<char> a1))
    {
        if (!strcasecmp(*nameTree.as<uint32_t>(), a1))
            return nameTree;
        for (Pointer<NameTree> firstChild = nameTree->firstChild; turn(firstChild); firstChild = firstChild->next)
        {
            Pointer<NameTree> search_tree2 = search_tree(firstChild, a1);
            if (search_tree2)
                return search_tree2;
        }
        return nullptr;
    }

    // ReadBGSync(): it calls ReadBG.
    DC_FUNCTION(0x13ee30, "ReadBGSync__Fv", int, ReadBGSync, ())
    {
        ReadBG();
        Pointer<int> words = bg_read_info.as<int>();
        int i = 0;
        while (turn(i < 32))
        {
            if (*words && (!words[1] || !words[2]))
                break;
            i++;
            words += 39;
        }
        if (i == 32)
            return 0;
        return 1;
    }

    // BreakReadBG(): it calls sceCdBreak, InitReadBG.
    DC_FUNCTION(0x13eec0, "BreakReadBG__Fv", int, BreakReadBG, ())
    {
        int sceCdBreak2 = sceCdBreak();
        InitReadBG();
        return sceCdBreak2;
    }
}
