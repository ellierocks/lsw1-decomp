#ifndef LSW_GAMEFLAGS_H
#define LSW_GAMEFLAGS_H

// flags of a CHARACTERDATA. evidence: the words of the file of the characters (config.c) that set them
enum {
    CDATA_LOADED = 0x1, // its file was read
    CDATA_BADDIE = 0x4,
    CDATA_JEDI = 0x8,
    CDATA_DROID = 0x10,
    CDATA_PROTOCOL = 0x20,
    CDATA_ASTROMECH = 0x40,
    CDATA_BLASTER = 0x80,
    CDATA_ORIENTATE = 0x100,
    CDATA_NEUTRAL = 0x200,
    CDATA_CAN_OPEN_DOORS = 0x400,
    CDATA_NON_STICK = 0x800,
    CDATA_SPHERE = 0x1000,
    CDATA_CAN_SHOOT_OFFSCREEN = 0x2000,
    CDATA_BIG_VEHICLE = 0x4000,
    CDATA_DONTPUSH = 0x8000,
    CDATA_JETPACK = 0x10000,
    CDATA_POD = 0x20000,
    CDATA_COMPLEX_SHADOW = 0x40000,
    CDATA_HEAVY_ROBOT = 0x80000,
    CDATA_HEADMOVEMENT2 = 0x100000,
    CDATA_HIGH_JUMP = 0x200000,
    CDATA_TELEPORT = 0x400000,
    CDATA_UNTARGETABLE = 0x800000,
    CDATA_ZIPUP = 0x1000000,
    CDATA_GUNGAN = 0x2000000,
    CDATA_CANNOTBIGJUMP = 0x4000000,
    CDATA_NO_OFFPATH_RESPAWN = 0x8000000,
};

// flags of an OBSTACLE_s. evidence: the words of the file of a level (config.c). guess: the names of those with a
// remark
enum {
    OBST_ANY_CONTACT = 0x1,
    OBST_NO_PLAYER_COLLISION = 0x2,
    OBST_SFX_LOOP = 0x4,
    OBST_LOCKED = 0x8,
    OBST_LOCK_INTERFACE = 0x10,
    OBST_FINISHED = 0x20, // it stays as it is (SetDoorFinished)
    OBST_CHECK_GROUND = 0x40,
    OBST_OPENING = 0x80, // it was told to open
    OBST_STAY_OPEN = 0x100,
    OBST_DROID = 0x200,
    OBST_PROTOCOL = 0x400,
    OBST_DOORANIM_WAITOFF = 0x800,
    OBST_OPEN = 0x1000, // its animations are at the end
    OBST_CLOSED = 0x2000, // or at the start
    OBST_NON_TIPTOE = 0x4000,
    OBST_ON_ANIM_START = 0x8000,
    OBST_RESET_ANIMS = 0x10000,
    OBST_OFF = 0x20000, // another of its chain is there
    OBST_AUTO_START = 0x40000,
    OBST_PLAYERS_ONLY = 0x80000,
    OBST_ACTIVE_PLAYERS_ONLY = 0x100000,
    OBST_PLAYERS_1_AND_2_ONLY = 0x200000,
    OBST_RELOCK = 0x400000,
    OBST_ALL_PLAYERS = 0x800000,
    OBST_FORCE_COMPLETE = 0x1000000,
    OBST_NO_CAMERA_TRIGGER = 0x2000000,
    OBST_DOOR_BECOME_NORMAL = 0x4000000,
    OBST_SFX_PLAYING = 0x8000000, // the sound of its animation goes
    OBST_PANEL = 0x10000000, // it sounds like the panel of a door
};

// flags of an OBSTACLEOBJ. evidence: the words behind its name in the same file
enum {
    OBSTOBJ_NO_COLLISION = 0x1,
    OBSTOBJ_TER_COLLISION = 0x2,
    OBSTOBJ_STOP = 0x4,
    OBSTOBJ_TRIGGER = 0x8,
    OBSTOBJ_ANIM_TRIGGER = 0x10,
    OBSTOBJ_CAM_FOLLOW = 0x20,
    OBSTOBJ_SHOVE = 0x40,
};

// guess: the names: flags of a force_s
enum {
    FORCEOBJ_DONE = 0x1, // it is at its end
    FORCEOBJ_MOVING = 0x2, // somebody moves it, or it was hit
    FORCEOBJ_TWIN = 0x4, // it has a twin that takes its place
    FORCEOBJ_HIT_BOLT = 0x8, // what hit it
    FORCEOBJ_HIT_SABRE = 0x10,
    FORCEOBJ_HIT_OTHER = 0x20,
    FORCEOBJ_HELD = 0x40,
    FORCEOBJ_UNSTACK = 0x80, // a part goes back from its stack
    FORCEOBJ_FINISHED = 0x100, // nothing can be done with it any more
    FORCEOBJ_DECAL = 0x200, // its decal has grown
    FORCEOBJ_BREAK = 0x800, // it breaks at the next frame
    FORCEOBJ_USED = 0x1000,
    FORCEOBJ_OFF = 0x2000, // UpdateForce leaves it out
    FORCEOBJ_RETURN_SFX = 0x4000, // its sounds were played
    FORCEOBJ_COMPLETE_SFX = 0x8000,
};

// guess: the names: who and what can move an object of the Force
enum {
    FORCEUSE_JEDI = 0x80000000,
    FORCEUSE_SABRE = 0x40000000,
    FORCEUSE_BOLT = 0x20000000,
    FORCEUSE_DARK_JEDI = 0x10000000,
    FORCEUSE_REFLECTS = 0x04000000,
    FORCEUSE_ENEMY = 0x02000000, // enemies throw it
    FORCEUSE_THROUGH_WALLS = 0x01000000,
};

// flags of a BLOWUP. evidence: the words of the file of a level (config.c)
enum {
    BLOWUPF_NO_TERRAIN = 0x1,
    BLOWUPF_SPHERE = 0x2,
    BLOWUPF_EXPLOSION = 0x4,
    BLOWUPF_MINIKIT = 0x8,
    BLOWUPF_PUSH_EXPLOSION = 0x10,
};

// flags of a BLOWUPPIECE. evidence: as with BLOWUP
enum {
    BLOWUPPIECEF_OFF = 0x1,
    BLOWUPPIECEF_ON = 0x2,
    BLOWUPPIECEF_OBSTACLE_TRIGGER = 0x4,
    BLOWUPPIECEF_FORCE_TRIGGER = 0x8,
};

// flags of a PARTTYPE, a PART_s and an ADDPART_s, by the texts of the menu of the flags
enum {
    PART_DIE_WHEN_STOPPED = 0x1,
    PART_COLLIDE_CHARACTERS = 0x2,
    PART_ACTIVE_CHARACTERS_ONLY = 0x4,
    PART_DAMAGE_CHARACTERS = 0x8,
    PART_KEEP_OFF_SCREEN = 0x10,
    PART_COLLECTIBLE = 0x40,
    PART_ROTATE_RANDOMLY = 0x80,
    PART_NO_BOUNCE = 0x100,
    PART_CANNOT_BE_STOLEN = 0x200, // its slot
    PART_IGNORE_TERRAIN = 0x400,
    PART_FACE_MOVEMENT = 0x800,
    PART_NO_DRAW = 0x1000,
    PART_REAL_TIME_LIGHTING = 0x2000,
    PART_IGNORE_CREATURE = 0x4000,
    PART_THROWN = 0x8000,
    PART_CAN_DAMAGE_OWNER = 0x10000,
    PART_HAS_DEBRIS = 0x20000, // guess: the name; UpdatePartEmits sets it when the kind has debris
    PART_HAS_TRAIL = 0x40000,  // guess: the name; the same for the two trails
    PART_NOTE_PLATFORM = 0x80000, // guess: the name; a platform that it hits goes into part_platimpactlist
    PART_ROTATE_IN_LIMITS = 0x100000, // "Ordered Rotate Randomly": at most as fast as max_turn
    PART_NO_TRAIL_WHEN_STOPPED = 0x200000, // "Trails stop when Part stops"
    PART_TRIGGER_IN_CUTOFF = 0x400000, // the times begin anew when the camera comes inside of cutoff
    PART_NOT_BY_ENEMY = 0x800000, // guess: the name: only a player can deflect it
};

// guess: the names: flags of a GAMEMESSAGE_s
enum {
    GAMEMSG_IN_LEVEL = 0x1, // it stands in the level, not on the panel
    GAMEMSG_STAY_IN_LEVEL = 0x2, // and does so after the first frame
    GAMEMSG_LEVEL_SIZE = 0x4,
    GAMEMSG_TO_GOAL = 0x8, // it goes to its goal on the screen
    GAMEMSG_TO_LEVEL_GOAL = 0x10, // or in the level
    GAMEMSG_TO_GOAL_SIZE = 0x20,
    GAMEMSG_TO_LEVEL_SIZE = 0x40,
    GAMEMSG_ONE_FRAME = 0x80,
    GAMEMSG_EASE_IN = 0x100, // the ways to go
    GAMEMSG_EASE_OUT = 0x200,
    GAMEMSG_THERE_AND_BACK = 0x400,
    GAMEMSG_BACK_AND_THERE = 0x800,
    GAMEMSG_KEEP = 0x1000, // its place is not taken for a new one
    GAMEMSG_TEXT_STAYS = 0x2000, // the text is not copied
    GAMEMSG_FADE_OUT = 0x4000,
    GAMEMSG_USE_ALPHA = 0x8000,
};

// guess: the names: flags of a bolt_s
enum {
    BOLTF_HIT_FORCE = 0x1,
    BOLTF_NO_TERRAIN = 0x2,
    BOLTF_KEEP = 0x4, // its place is not taken for a new one
    BOLTF_HIT_FORCE2 = 0x8,
    BOLTF_KEEP_UNSEEN = 0x10,
    BOLTF_REFLECT_RANDOM = 0x20,
    BOLTF_PLAYERS_ONLY = 0x40,
    BOLTF_NOT_REFLECTED = 0x80,
};

// guess: the names: flags of a PLAYERPACKET_s
enum {
    PACKETF_BOOST_SFX = 0x80000000, // the sound of the boost was played
    PACKETF_HAS_GROUND = 0x40000000, // there is ground under it, or it needs none
    PACKETF_COMBO_ENDED = 0x20000000,
    PACKETF_SLIDING = 0x10000000,
    PACKETF_FIRE_ROCKET = 0x08000000,
    PACKETF_PASSIVE = 0x04000000, // the ship of a player who is not there: nothing hits it
    PACKETF_COMBO_IN_TIME = 0x02000000,
};

#define APIOBJF_OF_CHARACTER 0x46F8u // what the players exchange when they change over

// the low half of the flags of an APIOBJECT_s. evidence: the flags of the character type that they are copied from
// (AIManagerInit), and their uses
enum {
    APIOBJF_BADDIE = 0x1,
    APIOBJF_BIT1 = 0x2, // set when it is made, never read
    APIOBJF_NEUTRAL = 0x4,
    APIOBJF_CASTS_SHADOW = 0x40,
    APIOBJF_ORIGIN_BY_LOCATOR = 0x100, // its middle follows a locator of the model
    APIOBJF_CREATURE = 0x400, // one of the creatures of the level
    APIOBJF_NOT_DRAWN = 0x800,
    APIOBJF_NO_SHADOWS = 0x2000, // Action_NoShadows
    APIOBJF_RESPAWNS = 0x4000
};

// flags of a TERSURFACE_s: what a kind of ground, or of water or another layer, does
// guess: the names: by their uses
enum {
    TERSURFF_KILLS = 0x1,
    TERSURFF_REFLECTS = 0x2,
    TERSURFF_DUSTY = 0x4,
    TERSURFF_SHADE = 0x8,
    TERSURFF_GLARE = 0x10,
    TERSURFF_KILLS_AT_TOUCH = 0x40,
    TERSURFF_NOT_SAFE = 0x80,
    TERSURFF_HURTS = 0x100,
    TERSURFF_CONVEYOR = 0x200
};

// flags of a TURRET_s. evidence: the words of the file of a level (config.c). guess: the names of those with a remark
enum {
    TURRETF_INACTIVE = 0x1,
    TURRETF_NO_X_ROT = 0x2,
    TURRETF_SNAP_ROT = 0x4,
    TURRETF_TWO_BARRELS = 0x8, // it has a fire_offset2
    TURRETF_CAN_HIT_PLATFORMS = 0x10,
    TURRETF_DISABLES = 0x20, // the last hit disables it instead of destroying it
    TURRETF_DISABLED = 0x40, // it has been
    TURRETF_DESTROYED = 0x80,
    TURRETF_PREDICTIVE = 0x100 // it aims ahead of the player
};

// a phase of the fight in the arena of Geonosis
enum {
    JEDIBPHASE_STARTS,
    JEDIBPHASE_RUNS,
    JEDIBPHASE_OVER
};

// type of an OBSTACLE_s: "type=" of the level's text file
enum {
    OBSTACLETYPE_NONE,
    OBSTACLETYPE_DOOR,
    OBSTACLETYPE_GADGET
};

// flags of a DOOR_s. evidence: the words of the same file
enum {
    DOORF_ONE_WAY = 0x1,
    DOORF_CAM_LOOKATPLAYERS = 0x4,
    DOORF_DO_NOT_USE = 0x8
};

// flags of a TELEPORT. evidence: as with DOOR_s
enum {
    TELEPORTF_ONE_WAY = 0x1,
    TELEPORTF_RANGE = 0x2
};

// guess: the names: flags of a pickup_s
enum {
    PICKUPF_IN_AIR = 0x1, // it isn't put on the ground
    PICKUPF_VANISHES = 0x2, // when its life is over
    PICKUPF_VISIBLE = 0x4,
    PICKUPF_TURNS = 0x8,
    PICKUPF_BOBS = 0x10 // if it is in the air
};

// guess: the names: flags of a PICKUPTYPE_s
enum {
    PICKUPTYPEF_LEVEL_FLAG = 0x1, // level_flag of the pickup counts
    PICKUPTYPEF_SPARKS = 0x20
};

// guess: the names: flags of a RIPPLE: what changes with the time
enum {
    RIPPLEF_SIZE = 0x1,
    RIPPLEF_ALPHA = 0x2,
    RIPPLEF_COLOUR = 0x4,
    RIPPLEF_PLACE = 0x8
};

// GameObject_s.script_flags. evidence: the actions of the scripts that set them (gameaiscript.c)
enum {
    SCRIPTF_CAN_OPEN_DOORS = 0x1,
    SCRIPTF_CAN_COLLECT_COINS = 0x2,
    SCRIPTF_CAN_SHOOT_OFFSCREEN = 0x4
};

// guess: the names: ResetBits: what CheckResetBits puts back
enum {
    RESETBIT_AI = 0x1, // the creatures, the scripts and the turrets
    RESETBIT_HEARTS = 0x2,
    RESETBIT_INVULNERABLE = 0x4, // the players are so for a while
    RESETBIT_THROUGH_DOOR = 0x8,
    RESETBIT_PLAYERS = 0x10,
    RESETBIT_OBSTACLES = 0x20,
    RESETBIT_FORCE = 0x40 // and what blows up
};

// guess: the names: flags of a CONFIGCOMMAND_s: what the word is followed by, and its function gets
enum {
    CONFIGF_INT = 0x1,
    CONFIGF_FLOAT = 0x2,
    CONFIGF_TEXT = 0x4 // the place in the text
};

// guess: the names: options.option1 of Action_EngageOpponent. evidence: the words of the script that set them
enum {
    ENGAGEF_OFFSCREEN = 0x1,
    ENGAGEF_MIN_RANGE = 0x2,
    ENGAGEF_NO_FIRE_IN_MINICUT = 0x4
};

// PLAYERPACKET.kill_state: how a character dies, that has fallen into something deadly. guess: the names
enum {
    KILLSTATE_FALLS = 1, // until it is on the ground or out of sight
    KILLSTATE_SINKS, // slowly
    KILLSTATE_AT_TOUCH // or as soon as it touches something
};

// GameObject_s.api.dead, and how for KillGameObject. guess: the names. With any other number it shrinks
enum {
    DEATH_SHRINK = 1,
    DEATH_AT_ONCE = 3,
    DEATH_BELOW = 4, // only for how: at once too, for who fell too deep
    DEATH_SILENT = 5 // only for how: at once, without debris and sound
};

// guess: the name. The hearts of who is played
#define PLAYER_HIT_POINTS 4

// .hover_phase. guess: the names
enum {
    HOVERPHASE_NONE,
    HOVERPHASE_HOVER, // with the jetpack or as Yoda does
    HOVERPHASE_FLOAT, // at the top of a gliding jump
    HOVERPHASE_SINK // down from there
};

// .weapon_moving. guess: the names
enum { WEAPONMOVE_OUT = 1, WEAPONMOVE_IN };

#endif
