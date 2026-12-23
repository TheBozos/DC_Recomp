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
    DC_FUNCTION(0x1285f0, "StrCmp__FPcPc", int, StrCmp, (Pointer<char> nameA, Pointer<char> nameB))
    {
        Pointer<char> text = nameA;
        Pointer<char> text2 = nameB;
        int count = 0;
        int count2 = 0;
        for (;;)
        {
            int letter = *text;
            if (!letter)
                break;
            loopTurned();
            if (int8_t(letter) == 95 && text[1] == 95)
                break;
            count++;
            text++;
        }
        for (;;)
        {
            int letter = *text2;
            if (!letter)
                break;
            loopTurned();
            if (int8_t(letter) == 95 && text2[1] == 95)
                break;
            count2++;
            text2++;
        }
        if (count != count2)
            return 0;
        for (int i = 0; turn(i < count); i++)
        {
            if (*nameA != *nameB)
                return 0;
            nameA++;
            nameB++;
        }
        return 1;
    }

    DC_FUNCTION(0x13eef0, "search_tree__FP9NAME_TREEPc", Pointer<NameTree>, search_tree, (Pointer<NameTree> nameTree, Pointer<char> text))
    {
        if (!strcasecmp(nameTree->name, text))
            return nameTree;
        for (Pointer<NameTree> firstChild = nameTree->firstChild; turn(firstChild); firstChild = firstChild->next)
        {
            Pointer<NameTree> node = search_tree(firstChild, text);
            if (node)
                return node;
        }
        return nullptr;
    }

    // ReadBGSync(): it calls ReadBG.
    DC_FUNCTION(0x13ee30, "ReadBGSync__Fv", int, ReadBGSync, ())
    {
        ReadBG();
        Pointer<int> words = bg_read_info.as<int>();
        int i = 0;
        for (; turn(i < 32); i++, words += 39)
        {
            if (*words && (!words[1] || !words[2]))
                break;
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
