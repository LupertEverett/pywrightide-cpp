#include <string>

#include "ILexer.h"
#include "Scintilla.h"
#include "SciLexer.h"
#include "WordList.h"

static const char* const _wsCommands = 
    "emo gui Back Button Wait Input menu list li showlist forgetlist forgetlistitem present "
    "examine region print include nt goto label penalty pause timer waitenter mus sfx movie exit "
    "endscript casemenu script top cross endcross statement resume cross_restart clearcross "
    "next_statement prev_statement setflag delflag flag noflag set setvar joinvar addvar subvar divvar mulvar absvar "
    "random getvar is isnot isempty isnotempty isnumber exportvars importvars savegame loadgame deletegame "
    "addev delev draw_off draw_on scroll rotate macro endmacro "
    "icon title author version horizontal vertical length loops framedelay blinkmode blipsound framecompress "
    "fg bg ev zoom char delete shake is_ex setvar_ex filewrite screenshot bemo clear textblock textbox "
    "locked_cases addcase wincase resetcase examine3d localmenu region3d "
    "game controlanim globaldelay gamemenu getprop setprop debug fade grey invert tint in out obj "
    "framerate step set_ex showrecord surf3d mesh"
;