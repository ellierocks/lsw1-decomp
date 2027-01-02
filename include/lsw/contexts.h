#ifndef LSW_CONTEXTS_H
#define LSW_CONTEXTS_H

// packet->context: what a creature is busy with. Each is named after the function that starts it; CInfo has the rules
// of each
enum {
    CONTEXT_NONE = -1,
    CONTEXT_JUMP,
    CONTEXT_LAND,
    CONTEXT_LAND2, // after the second jump
    CONTEXT_LANDFLIP,
    CONTEXT_LANDCOMBO,
    CONTEXT_COMBO,
    CONTEXT_WEAPONIN = 7,
    CONTEXT_WEAPONOUT,
    CONTEXT_FORCE,
    CONTEXT_COMBOEND,
    CONTEXT_SHOOTEND, // guess: what is left of the time of a shot
    CONTEXT_INTERFACE,
    CONTEXT_BLOCK,
    CONTEXT_LANDLUNGE,
    CONTEXT_LANDSLAM,
    CONTEXT_ROLL,
    CONTEXT_FOLD, // a droideka
    CONTEXT_TELEPORT,
    CONTEXT_SWIPE,
    CONTEXT_ZIPUP,
    CONTEXT_TUBE,
    CONTEXT_FORCETHROW,
    CONTEXT_JETPACKUP,
    CONTEXT_ROCKET,
    CONTEXT_TAKEHIT,
    CONTEXT_ZAP,
    CONTEXT_DEACTIVATED,
    CONTEXT_COMBOROTATE,
    CONTEXT_JETPACKLAND,
    CONTEXT_COMMUNICATE,
    CONTEXT_FORCEPUSH,
    CONTEXT_FORCEPUSHED,
    CONTEXT_FORCEDEFLECT,
    CONTEXT_FORCEFREEZE,
    CONTEXT_FORCEFROZEN,
    CONTEXT_BIGJUMP,
    CONTEXT_BACKFLIP,
    CONTEXT_RECOIL,
    CONTEXT_LIGHTNING,
    CONTEXT_FORCEDBACK,
    CONTEXT_DROPIN,
    CONTEXT_DROPOUT,
};

// packet->jump_type: the jump that CONTEXT_JUMP is about, named after its animation
enum {
    JUMPTYPE_PLAIN,
    JUMPTYPE_BACKFLIP,
    JUMPTYPE_COMBO,
    JUMPTYPE_LUNGE,
    JUMPTYPE_SLAM,
    JUMPTYPE_GLIDE, // an astromech
    JUMPTYPE_ZIPUP, // off the end of a grapple
};

// guess: the names: the rules of a context, in CInfo
enum {
    CONTEXTF_NO_TURN = 0x1, // it doesn't turn to where the stick points
    CONTEXTF_NO_MOVE = 0x2,
    CONTEXTF_LANDING = 0x4, // the end of a jump: the next action can break it off
    CONTEXTF_FALLS = 0x8, // with ANIM_FALL
};

// guess: the names: packet->teleport_phase
enum {
    TELEPORTPHASE_IN = 1,
    TELEPORTPHASE_THROUGH,
    TELEPORTPHASE_OUT,
};

// packet->combo_hit: the blow of the set, named after its animation (ANIM_COMBO1_1B and ANIM_COMBO2_1B are the first
// ones)
enum {
    COMBOHIT_1B = 1,
    COMBOHIT_2A,
    COMBOHIT_2B, // the button was pressed in time
    COMBOHIT_3A,
    COMBOHIT_3B,
    COMBOHIT_3C,
    COMBOHIT_3D, // in time twice
};

// guess: the names: what an opponent is wanted for (SetComboOpponent)
enum {
    COMBOAIM_BLOW,
    COMBOAIM_JUMP,
    COMBOAIM_SWIPE, // behind it too
    COMBOAIM_LUNGE,
};

// guess: the names: packet->sabre_flags: what the blade does in this frame
enum {
    SABREF_TOUCHES = 0x1, // it sparks at others and pushes them away
    SABREF_STREAK = 0x2, // it leaves a streak of light
    SABREF_HITS = 0x4,
};

// guess: the names: packet->shot_side: the guns that shoot
enum {
    SHOTSIDE_BOTH = 1,
    SHOTSIDE_FIRST,
    SHOTSIDE_SECOND,
};

// guess: the names: packet->glow_kind: what glow_object is
enum {
    GLOWKIND_FORCE,
    GLOWKIND_CREATURE,
    GLOWKIND_PART,
};

// guess: the names: packet->hit_side: on which side of a beam the vehicle was that it hit (levels.c)
enum {
    HITSIDE_BEHIND = 3,
    HITSIDE_BEFORE,
};

#endif
