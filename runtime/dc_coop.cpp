// Co-op: up to three more players in the dungeon (dc_coop.h). "The second player" below is each of them in turn.
//
// What the game has: one player, CharaMain (a CCharacter of 0x11B0 bytes at 0x1EA1D20), loaded by the dungeon's
// LoadChara2 into the character pool (CDataAlloc2 0x1F06660: Toan takes 1.76 MB of its 3.36 MB) with its textures in
// block 0x11, moved by MoveChara and drawn by Draw_MainUnit (ReloadTexture(0x11), TextureAnime, Draw). Its pose:
// CCharacter::Step applies the motion bank (Toan has one, embedded at +0x2E0; its MOTION_STATE at +0x2F0..+0x340: the
// time, the blend to a new motion, the motion and the previous one) to the frame tree at +0xBC, which is model data.
// +0xC68 picks the motion (0 standing, 1 running, 36 a swing...). The pose is a function of that state alone, so one
// model serves two figures if each has its own state and the tree is posed for each before it is drawn.
//
// Players 2 to 4: their states, their models and files in the RAM past the console's 32 MB (the engine's
// BOZO_EE_RAM_MB 64; the game never reaches it), so save states and an online session's RAM hashes cover them. Each
// moves with their own pad only (pad slots 1-3: the same input on every machine); they take part online as the
// session's players, here player 2 always (DC_COOP=1) and players 3 and 4 with a pad. Each frame, as Draw_MainUnit draws Toan: CharaMain is set aside, given the second player's place and
// motion state, stepped (the tree takes its pose, its time goes on) and drawn; then CharaMain is put back and Toan's
// pose is applied again: his motion state as the game's own Step found it this frame (kept by a hook on Step), stepped
// under the game's MotionStopFlag, which poses without moving time on: the pose the game gave him.
//
// Toan's poncho: CCloth objects (CharaMain+0xC74, up to four) simulated in world space by ClothStep after Step (the
// dungeon's motionDrive) and drawn by Draw. The second player has its own copy of their simulation (g_clothArea),
// swapped in around its step and draw, set at rest on its bones when it appears (ClothStep with -1).
//
// Walls and floors: MoveChara's own collision for the second player. The polygons near it (the map's parts, its
// objects, CDungeonMap::CreateCollision, and on fixed floors CDranMapField::AddCollision) are gathered into a buffer
// of the co-op area as MoveChara gathers them around Toan, then MoveCheck moves it, falling at the game's gravity.
//
// The weapon: its own CCharacter (gp-0x6300), its root frame referring to Toan's hand frame (EquipReAttach), drawn by
// Draw_MainUnit after Toan with texture block 0x1D. Drawn right after the second player, while the tree holds their
// pose, it is in their hand. The shadow: a second model (CharaMain+0xC0) that ShadowStep poses from the body's motion
// state and DrawShadow lays on the floor at the object's place; a hook on DrawShadow draws the second player's first
// (their place and motion state, ShadowStep, DrawShadow), then poses Toan's again.
//
// Attacks: Toan's sword combo as ToanKey_Play plays it. The attack button (PadInput_OK) starts swing 1 (motion 0x24);
// pressed again during a swing, the next follows at its end (up to 0x28), else the player stands. In each swing's
// window of motion time a hit sphere is set at the weapon's tip (its frame dcol1) in NowColData, with the weapon's
// attack, basic_damage's attributes and a knock-back from the player: the monsters take it at their next step
// (motionDrive steps them, then retires the spheres), as they take Toan's.
//
// Monsters: their scripts see the player through built-ins that read Toan's place (CharaMain+0x10): _GET_POSITION,
// _GET_DISTANCE, _CHK_USER_INNER_PRODUCT. Each monster goes for the nearer player (switching only when the other is
// clearly nearer): for the second player's, hooks on those built-ins run them on a copy of the context with the second
// player's place there, then put Toan's back. Their hits (CheckDmg's spheres, which BtCheckDamageProc tests Toan
// against) are tested against the second player too: one that lands is used up, and they are knocked back, play the
// damage motion and are spared for a while, as Toan is.
//
// Life: the second player has their own, up to Toan's maximum (the same character); a hit takes the monster's attack
// less Toan's defence, as BtCheckDamageProc counts it, and shows the number over them. At 0 they fall (Toan's motions
// 4 then 5) and lie out of the fight (the monsters leave them) until a standing player has stood beside them for
// three seconds; then they get up (motion 7) with half their life. A Revival Powder in a quick slot spares them the
// fall, as it does the player. Player 1 goes down the same way while another player stands (oneDown): the game's own
// end (the run over, or another character to choose) comes only once every player is down. Back in town, everyone is
// up with their whole life, as the game gives its own characters. Their gauge: Toan's heart row as topStatusInfo draws it, under his rows (a hook on it draws it first).
// Healing as Toan's: the floor's heal zones and healing water fill their life, and Square eats the quick item shown
// (food: its life, one taken from the slot; the cures).
// Statuses as Toan's: a blow's (frozen, goo, poison; an amulet in a quick slot wards one off), timed out as his, and
// their own colour when drawn (BtStatusErrColorSet's; Toan's no longer lights them).
// Their own character: Select gives them the party's next (as the battle menu lists them; each keeps their own life).
// When it is not player 1's, its model and the weapon it has equipped are loaded as the dungeon loads Toan's, into the
// free top of the floor's monster pool, and drawn with texture groups of their own; their life and defence are that
// character's, their blows that weapon's.
// Their attacks are that character's, as its routine plays the player's (GoroKey_Play, UngagaKey_Play,
// BattleActionPlay_Jinn / _Ruby / _Ozumond): its motions, its windows of motion time, the button held or let go, their
// own attack gauge filled as motionDrive fills the player's. Goro's blow (held: a charge, then the smash and its wave),
// Ungaga's three blows (held: shots), Xiao's pebble (held: aimed), Ruby's shot (held: a charge, then one or two stronger),
// Osmond's gun (held: bullets and flashes, the gauge running down). Spheres at their weapon's frames as they are drawn,
// with their weapon's values (element, status, the monsters it hurts more); pebbles and bullets of their own (g_shots),
// stepped with them, the pebbles drawn as the game draws the player's (a hook on draw__5CSHOT). The shots that are
// effects (Goro's wave, Ungaga's and Ruby's shots, Osmond's flashes) use their weapon's effect, loaded with their model
// (Get_Main_EffectPtr's file, Entry2 as MainChara_Effect enters the player's, a texture group of its own), stepped with
// them and drawn after player 1's (a hook on CSHOT_EFFECT::Draw); as player 1's character, player 1's effect.
// Their weapon is their character's, the party's (as player 1's own character, the same one): it wears and grows as the
// player's does, by the game's own routine and counts. Their blows wear it as CheckDmg wears the player's (a hook tells
// a sphere of another character from player 1's), their shots as the character's routine does when it fires; a kill
// gives it the monster's ABS (or takes it, in the zone that drains it), as the game's Step gives the player's.
// The Limited Zones hold them as they hold player 1: one for a single character makes them that character (Select shut);
// the one that drains thirst five times faster has nothing to drain (they have no thirst).
// Monsters and player 2 stop each other as they do Toan: MoveCheck keeps them out of a monster's body, and a monster that
// came into theirs is put back on its edge (MoveCheck2's test; it is called directly, so no hook).
//
// Camera: the dungeon's CCameraFollow follows the point MoveChara gives it each frame (SetFollow: Toan's place, 13.5
// up), from its distance (+0x2D0) and height (+0x2D4). A hook before its Step moves that point halfway to the second
// player and draws the camera back and up (a steeper view, over the caves' walls) as far as it takes to keep both in
// the picture, eased; out again once player 2 is gone.
// Only for that step: the game's auto camera (autoCamTrial) works from its own values each frame, so they are put back.
#include "dc_coop.h"
#include "dc_actions.h"
#include "dc_caller.h"
#include "dc_native_api.h"
#include "dc_camera.h"
#include "bozo/ram_size.h"
#include "bozo/libs/libraries.h"
#include "bozo/net/rules.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <vector>

namespace dc::coop
{
    namespace
    {
        constexpr uint32_t kCharaMain = 0x01EA1D20u;                      // the player's CCharacter
        constexpr uint32_t kDraw = 0x00139310u, kDrawReturn = 0x01DAE1F4u; // CCharacter::Draw; its call in Draw_MainUnit
        constexpr uint32_t kSetPosition = 0x00138FB0u;                    // CCharacter::SetPosition(float, float, float)
        constexpr uint32_t kSetRotation = 0x00139150u;                    // CCharacter::SetRotation(float, float, float)
        constexpr uint32_t kDunResident = 0x01DB7450u;                    // a DUN overlay function: the overlay is in
        constexpr uint32_t kCamera = 0x01DC45E0u;                         // the dungeon's CCameraFollow (eye +0x260, look +0x270)
        constexpr uint32_t kMainMode = 0x002A2534u, kBtGameMode = 0x002A355Cu, kBtEventMode = 0x002A3608u;
        constexpr uint32_t kGameTask = 0x002A35ECu;                       // MoveChara's task: 0 free play
        constexpr uint32_t kStep = 0x00138530u;                           // CCharacter::Step
        constexpr uint32_t kMotionStop = 0x002A2478u;                     // CCharacter::MotionStopFlag: Step poses, time stays
        constexpr uint32_t kSize = 0x11B0u;                               // sizeof(CCharacter)
        constexpr uint32_t kMotionState = 0x2F0u, kMotionStateSize = 0x50u; // the embedded bank's MOTION_STATE
        constexpr uint32_t kMotionFields = 0xC60u, kMotionFieldsSize = 0x14u; // speed, flags, motion (+0xC68), status
        constexpr uint32_t kStanding = 0u, kRunning = 1u;                 // Toan's motions
        constexpr uint32_t kShadowStep = 0x00138C90u;                     // CCharacter::ShadowStep
        constexpr uint32_t kDrawShadow = 0x00139700u;                     // CCharacter::DrawShadow
        constexpr uint32_t kReloadTexture = 0x00133070u;                  // CTextureManager::ReloadTexture(packet, block)
        constexpr uint32_t kTextureManager = 0x01C75870u, kTexturePacket = 0x002A23C4u; // DUN's, and its packet
        constexpr uint32_t kCharaTextures = 0x11u, kWeaponTextures = 0x1Du;
        constexpr uint32_t kWeapon = 0x002A34F0u;                         // the weapon's CCharacter (0: none)
        constexpr uint32_t kWeaponShown = 0x01DC44D8u;                    // DUN: Draw_MainUnit draws the weapon
        // Attacks (ToanKey_Play's).
        constexpr uint32_t kPadInputOk = 0x002A348Cu;                     // the attack button, as the game's pad masks
        constexpr uint32_t kNowColData = 0x002A35E0u;                     // CCollisionData *: the frame's hit spheres
        constexpr uint32_t kCollisionSet = 0x001B57A0u;                   // CCollisionData::Set
        constexpr uint32_t kKickBack = 0x001B5AE0u;                       // CCollisionData::SetKickBack
        constexpr uint32_t kGetFramePos = 0x001B6F30u;                    // getFramePos(CFrameVu1 *, char *, float *)
        constexpr uint32_t kTipName = 0x0029FD78u;                        // "dcol1"
        constexpr uint32_t kFirstSwing = 0x24u, kSwings = 5u;
        constexpr float kLunge = 0.17f;     // from swing 1's start (0x2A1C98)...
        constexpr float kLungeEnd = 867.5f; // ...to swing 5's end (0x2A1CA4), when the combo goes on
        struct Swing
        {
            float from, to;       // the hit window, in motion time
            float radius;
            float push, lift;     // SetKickBack's
            float damage;         // times the weapon's attack
        };
        constexpr Swing kSwing[kSwings] = {{825.0f, 828.0f, 2.8f, 1.2f, 0.2f, 1.0f},
                                           {833.0f, 835.0f, 5.3f, 1.2f, 0.2f, 1.0f},
                                           {842.0f, 844.0f, 6.2f, 1.5f, 0.3f, 1.0f},
                                           {851.0f, 854.0f, 6.2f, 2.0f, 0.4f, 1.0f},
                                           {862.0f, 866.0f, 6.2f, 3.0f, 0.3f, 1.8f}};
        // Monsters.
        constexpr uint32_t kMonsterUnit = 0x002A34D0u;                    // CMonstorUnit *: +0x90 the monster stepping
        constexpr uint32_t kMonsters = 16u;
        constexpr uint32_t kBuiltins[] = {0x001E1DF0u,  // _GET_POSITION
                                          0x001E1D00u,  // _GET_DISTANCE
                                          0x001E2220u}; // _CHK_USER_INNER_PRODUCT
        constexpr uint32_t kBuiltinCount = sizeof kBuiltins / sizeof kBuiltins[0];
        // Knocked out: a player stays down until a standing player has been beside them for kReviveFrames (within
        // kReviveRange), or a Revival Powder in a quick slot brings them back at once (as it does the player).
        constexpr float kReviveRange = 25.0f;
        constexpr uint32_t kReviveFrames = 180u, kRevivalPowder = 0xB0u;
        // Player 1 down: MoveChara's task (gp-0x6204) 200 plays the fall (a powder: back at once), then 0xC9 (the run's
        // end) or 0xCA (another character, if one lives). Unknown tasks do nothing in MoveChara (its monsters, motionDrive,
        // still run): two of co-op's own hold player 1 lying, then getting up.
        constexpr uint32_t kFallTask = 200u, kHeldTask = 0x5C0u, kRisingTask = 0x5C1u;
        constexpr float kSwitch = 30.0f;                                  // nearer by this much: the other player
        constexpr uint32_t kCheckHitUser = 0x001B5920u;                   // CCollisionData::CheckHitUser(pos, mask, h)
        constexpr uint32_t kGetAmbient = 0x0012DD30u, kSetAmbient = 0x0012DD00u; // MGGetAmbient / MGSetAmbient(float *)
        constexpr uint32_t kHitHeights = 0x01DC1B40u;                     // DUN: the characters' heights for it
        constexpr uint32_t kHurt = 6u;                                    // Toan's damage motion
        constexpr uint32_t kHurtFrames = 128u, kSpared = 160u;          // motion 6 to t 333; BtCheckDamageProc's 0xA0
        constexpr float kKnock = 1.0f, kKnockDecay = 0.95f;               // about Toan's 21 units
        // Life.
        constexpr uint32_t kHitValues = 0x002A35D0u;                      // CHitValue *: the numbers over a hit
        constexpr uint32_t kHitValueEntry = 0x001B6300u;                  // HitValueEntry(pos, value, kind, frame)
        constexpr uint32_t kFall = 4u, kLying = 5u, kGetUp = 7u;          // Toan's motions
        constexpr uint32_t kFallFrames = 15u, kDownFrames = 600u, kGetUpFrames = 67u; // down: kDownFrames, less the fall's frames
        // Their gauge (topStatusInfo's heart row).
        constexpr uint32_t kTopStatus = 0x001B04F0u;                      // topStatusInfo(y, ., .)
        constexpr uint32_t kGetTexture = 0x001312D0u, kSprite = 0x0015C310u, kSpriteC4 = 0x0015E120u;
        constexpr uint32_t kValuePrint = 0x001B0060u, kStatusPal = 0x001B03F0u, kStatusPal2 = 0x001B0470u;
        constexpr uint32_t kStatusTexture = 0x0029B550u, kSlashTexture = 0x0029B540u;
        constexpr uint32_t kAlarmRate = 0x002A2B90u, kGaugeScale = 0x002A1E00u, kAlarmLevel = 0x002A1D0Cu;
        constexpr int32_t kGaugeRow = 0x36, kGaugeStep = 0x14;            // under Toan's three rows, one a player
        constexpr uint32_t kClothStep = 0x00138E50u;                      // CCharacter::ClothStep(int): -1 rest, 0 a step
        constexpr uint32_t kClothList = 0xC74u;                           // CharaMain: its CCloth pointers (four)
        constexpr uint32_t kCloths = 4u;
        constexpr uint32_t kClothBegin = 0x40u, kClothEnd = 0x8550u;      // a CCloth's simulation (sizeof(CCloth) 0x8550)
        // Collision (MoveChara's): routines, and the globals it reads (GP-relative: _gp 0x2A97F0).
        constexpr uint32_t kFrameSetRotation = 0x00128DC0u;               // CFrame::SetRotation(float, float, float)
        constexpr uint32_t kFrameSetPosition = 0x00127E80u;               // CFrame::SetPosition(float, float, float)
        constexpr uint32_t kFrameSetPositionV = 0x00127EE0u;              // CFrame::SetPosition(float *)
        constexpr uint32_t kPickUpNearPoly = 0x0012A390u;                 // CFrame::PickUpNearPoly(CCPoly *, CBoxVu0 &)
        constexpr uint32_t kCreateCollision = 0x001C5270u;                // CDungeonMap::CreateCollision(CCPoly *, box, n)
        constexpr uint32_t kAddCollision = 0x001CD510u;                   // CDranMapField::AddCollision(CCPoly *, n, box)
        constexpr uint32_t kMoveCheck = 0x0014A680u;                      // MoveCheck(pos, move, out, info, polys, n, flags)
        constexpr uint32_t kDungeonMap = 0x002A34B8u, kMapField = 0x002A34BCu, kDungeonInfo = 0x002A3468u;
        constexpr uint32_t kGravity = 0x002A1870u, kPi = 0x002A18A0u;
        constexpr uint32_t kCollisionOn = 0x01D56474u;                    // DUN: 0, MoveChara moves without collision
        constexpr uint32_t kPolySize = 0x50u, kPolyMax = 400u;            // a CCPoly; MoveChara's buffer holds 400
        constexpr uint32_t kReturnSentinel = 0x00080000u;                 // not code: a routine's jr ra lands here

        // Players 2 to 4, in the RAM past the console's 32 MB (the engine's BOZO_EE_RAM_MB 64): the game never reaches
        // it, save states and an online session's hashes cover it. A header shared by all, then each player's area
        // (their state, scratch for the routines called for them, their cloths, the polygons near them, their shots),
        // then each player's region: the pool their own model is loaded into and the buffer its files are read into.
        constexpr uint32_t kPlayers = 4u;                                 // player 1 (the game's) and three more
        constexpr uint32_t kCoop = bozo::kConsoleRamSize;
        static_assert(bozo::kRamSize >= kCoop + 0x2000000u, "co-op: the engine's BOZO_EE_RAM_MB 64");
        constexpr uint32_t kShared = kCoop;
        constexpr uint32_t kAreas = kCoop + 0x10000u, kAreaSize = 0x40000u;
        constexpr uint32_t kScratchAt = 0x200u, kClothAt = 0x400u, kPolysAt = 0x22000u, kShotsAt = 0x2A000u;
        constexpr uint32_t kPoolAt = 0x2B000u;                            // their pool's CDataAlloc2 (16 bytes)
        constexpr uint32_t kRegions = kCoop + 0x100000u, kRegionSize = 0xA00000u;
        constexpr uint32_t kPoolSize = 0x580000u, kFilesSize = kRegionSize - kPoolSize;
        static_assert(kAreas + (kPlayers - 1u) * kAreaSize <= kRegions);
        static_assert(kRegions + (kPlayers - 1u) * kRegionSize <= kCoop + 0x2000000u);
        constexpr uint32_t kMagic = 0x504F4F43u; // "COOP"

        // The player the routines below work for (1-3), and their area's parts.
        uint32_t g_player = 1u, g_state = kAreas, g_scratch = kAreas + kScratchAt, g_clothArea = kAreas + kClothAt;
        uint32_t g_polys = kAreas + kPolysAt, g_shots = kAreas + kShotsAt, g_pool = kAreas + kPoolAt;
        uint32_t areaOf(uint32_t p) { return kAreas + (p - 1u) * kAreaSize; }
        uint32_t regionOf(uint32_t p) { return kRegions + (p - 1u) * kRegionSize; }
        void use(uint32_t p)
        {
            g_player = p, g_state = areaOf(p), g_scratch = g_state + kScratchAt, g_clothArea = g_state + kClothAt;
            g_polys = g_state + kPolysAt, g_shots = g_state + kShotsAt, g_pool = g_state + kPoolAt;
        }

        // What all players share: player 1's motion state as the game's Step found it this frame (valid: kept since
        // the last draw), the camera drawn back, the player each monster goes for.
        struct Shared
        {
            uint32_t magic;
            uint32_t toanValid;
            uint8_t toanState[kMotionStateSize];
            uint8_t toanFields[kMotionFieldsSize];
            float back;                // the camera: how far it is drawn back for all (eased)
            uint8_t whom[kMonsters];   // 0: player 1, else that player (1-3)
            // Player 1 knocked out while another player stands: held lying (kHeldTask), then getting up (kRisingTask).
            uint32_t oneDown;          // 0, kHeldTask or kRisingTask
            uint32_t oneRevive;        // frames a standing player has been beside them
            uint32_t oneRise;          // frames of getting up left
            uint32_t oneThen;          // the game's next task when they fell (0xC9: the run's end, 0xCA: another character)
            // Each player's own view (ownView): how far its eye may be from what it looks at, before a wall (0: no limit).
            float reach[kPlayers];
            // And where that eye is, as a move of the shared camera's eye (bit p of views: player p has one).
            float view[kPlayers][3];
            uint32_t views;
        };
        // A WEAPON_HAVE (0xF8 bytes) the game's routines see as NowWeaponHave while they wear another character's weapon.
        constexpr uint32_t kWearCopy = kShared + 0x1000u;
        static_assert(sizeof(Shared) <= 0x1000u && 0x1000u + 0x100u <= kAreas - kCoop);
        struct State
        {
            uint32_t magic, active;
            float x, y, z, yaw;
            uint32_t motion;
            uint32_t revive;     // knocked out: frames a standing player has been beside them
            uint8_t motionState[kMotionStateSize];
            uint8_t motionFields[kMotionFieldsSize];
            uint32_t clothValid; // their cloth area holds their cloths (else: put at rest)
            float vy;            // falling speed (MoveChara's 0x1DC2554 for Toan)
            uint32_t buttons;    // the pad's buttons last frame (presses)
            uint32_t swing;      // 1-5: the combo's swing playing (0: none)
            uint32_t queued;     // the attack pressed during it: the next swing follows
            uint32_t hit;        // 1-5: this frame's swing is in its hit window (second() sets the sphere)
            float lunge;         // the combo's step forward, a frame (ToanKey_Play's 0x1DC4590)
            uint32_t hurt;       // frames of the damage motion left
            uint32_t spared;     // frames no hit lands
            float kx, kz;        // the knock-back, a frame
            int32_t life;        // their life (lifeSet: counted)
            uint32_t lifeSet;
            uint32_t down;       // frames lying left (0: up)
            uint32_t rising;     // frames of getting up left
            uint32_t healing;    // in a heal zone or healing water last frame
            uint32_t ailments;   // their statuses, the game's bits (kFrozen, kGoo, kPoison, kStrong)
            int32_t ailTime;     // frames left of kFrozen / kStrong (then all clear, as the game's)
            uint32_t poisonCount;
            uint32_t seed;       // their rolls (the game rolls rand(); a generator of their own leaves its sequence be)
            uint32_t chara;      // their character (0 Toan, 1 Xiao, 2 Goro, 3 Ruby, 4 Ungaga, 5 Osmond)
            uint32_t block;      // their own model's block, their region's start (0: none), loaded for blockChara / blockWeapon
            uint32_t records[3]; // its first texture record of each kind (body, weapon, effect; 0: none), parked
            uint32_t poolBase;   // the floor's pool's base when a load failed (another floor: another base)
            uint32_t blockChara, blockWeapon;
            uint32_t failed;     // chara + 1 that could not be loaded on this floor (poolBase): not tried again
            int32_t lives[6];    // each character's life while another plays (livesSet: bits by character)
            uint32_t livesSet;
            // The other characters' attacks (s.swing 1 while one plays).
            uint32_t act;        // the attack's motion playing
            float gauge;         // their attack gauge, 0-100 (the game's 0x1DC44C8 for its player)
            uint32_t released;   // the attack button let go since the attack (or its part) began
            int32_t charge;      // frames charged (Goro, Ruby), frames to the next shot (Ungaga)
            int32_t cool;        // Ungaga: frames before another combo
            uint32_t over;       // Osmond: the gauge emptied (he fires again once it is full)
            uint32_t glow;       // Ruby's charging glow: its effect slot + 1 (0: none)
            int32_t burst, flash; // Osmond: frames to the next bullet, to the next muzzle flash
            float t;             // the motion time the attack works from this frame
        };
        static_assert(sizeof(State) <= kScratchAt && sizeof(Shared) <= kAreas - kShared);
        // Their shots in flight (Xiao's pebbles, Osmond's bullets), after the polygons.
        struct Shot
        {
            float x, y, z, vx, vy, vz;
            int32_t life;     // frames left (a bullet: frames flown)
            uint16_t kind;    // kPebble, kBullet (0: none)
            int16_t damage;
        };
        constexpr uint32_t kShotCount = 16u;
        constexpr uint16_t kPebble = 1u, kBullet = 2u;
        static_assert(kClothAt + kCloths * (kClothEnd - kClothBegin) <= kPolysAt);
        static_assert(kPolysAt + kPolyMax * kPolySize <= kShotsAt && kShotsAt + kShotCount * sizeof(Shot) <= kPoolAt);
        static_assert(kPoolAt + 16u <= kAreaSize);

        constexpr float kSpeed = 1.45f;    // per frame, Toan's run
        constexpr float kSpawn = 12.0f;    // beside player 1 (a wall in the way: as far as it lets)
        constexpr float kLeash = 300.0f;   // farther (another floor, a teleport): back beside player 1
        // Where each appears beside player 1: player 2 on one side, 3 on the other, 4 behind.
        constexpr float kSpawnAt[kPlayers][2] = {{0.0f, 0.0f}, {kSpawn, 0.0f}, {-kSpawn, 0.0f}, {0.0f, -kSpawn}};

        RecompiledFunction g_draw = nullptr, g_step = nullptr, g_shadow = nullptr;
        RecompiledFunction g_builtin[kBuiltinCount] = {};
        // Their weapons' wear and ABS (as the game's for the player): BattleSubWeaponDmg(amount, extra) wears the
        // character's equipped weapon (UserStatus+4's, its stats as NowWeaponHave holds them); its only caller,
        // SwordDmgCheck1 (DUN), runs it for the player's hits (CheckDmg) and shots. A kill counts at AddKills (CheckDmg).
        constexpr uint32_t kWear = 0x001B5D90u, kAddKills = 0x001BF700u, kLostGateKey = 0x001BDBC0u;
        RecompiledFunction g_wear = nullptr, g_addKills = nullptr, g_lostGateKey = nullptr;

        // Where the game's bytes live (setHome): the decompiled game keeps its variables and data in native memory, not in
        // guest RAM. The co-op area is past the console's 32 MB: always guest RAM.
        uint8_t *(*g_home)(uint8_t *ram, uint32_t address) = nullptr;
        uint8_t *(*g_span)(uint32_t address, uint32_t size) = nullptr;
        constexpr uint32_t kSmallData = 0x002A1E80u, kSmallDataEnd = 0x002AA010u; // the ELF's .sdata and .sbss
        uint8_t *at(const uint8_t *ram, uint32_t a)
        {
            uint8_t *const r = const_cast<uint8_t *>(ram);
            a &= bozo::kRamMask;
            return g_home && a < kCoop ? g_home(r, a) : r + a;
        }
        uint8_t rd8(const uint8_t *ram, uint32_t a) { return *at(ram, a); }
        void wr8(uint8_t *ram, uint32_t a, uint8_t v) { *at(ram, a) = v; }
        // `size` bytes at a, in the pieces they live in: each(host bytes, offset, count). Never kept across a call: the
        // game's data may move between its native home and guest RAM.
        template <typename Each>
        void pieces(const uint8_t *ram, uint32_t a, uint32_t size, Each each)
        {
            a &= bozo::kRamMask;
            if (!g_home || a >= kCoop)
                return each(const_cast<uint8_t *>(ram) + a, 0u, size);
            // The game's variables (its small data) live on their own, one by one: only at() finds them. A range there, in
            // the data block around them, would reach the dead copies.
            const bool variables = a < kSmallDataEnd && a + size > kSmallData;
            if (uint8_t *whole = g_span && !variables ? g_span(a, size) : nullptr)
                return each(whole, 0u, size);
            for (uint32_t i = 0; i < size; ++i)
                each(at(ram, a + i), i, 1u);
        }
        void get(const uint8_t *ram, uint32_t a, void *out, uint32_t size)
        {
            pieces(ram, a, size, [&](uint8_t *p, uint32_t i, uint32_t n) { std::memcpy(static_cast<uint8_t *>(out) + i, p, n); });
        }
        void put(uint8_t *ram, uint32_t a, const void *in, uint32_t size)
        {
            pieces(ram, a, size, [&](uint8_t *p, uint32_t i, uint32_t n) { std::memcpy(p, static_cast<const uint8_t *>(in) + i, n); });
        }
        void copy(uint8_t *ram, uint32_t to, uint32_t from, uint32_t size)
        {
            static std::vector<uint8_t> bytes; // the game's thread only
            bytes.resize(size);
            get(ram, from, bytes.data(), size);
            put(ram, to, bytes.data(), size);
        }
        void fill(uint8_t *ram, uint32_t a, int value, uint32_t size)
        {
            pieces(ram, a, size, [&](uint8_t *p, uint32_t, uint32_t n) { std::memset(p, value, n); });
        }

        uint32_t rd32(const uint8_t *ram, uint32_t a)
        {
            uint32_t v;
            std::memcpy(&v, at(ram, a), 4);
            return v;
        }
        float rdf(const uint8_t *ram, uint32_t a)
        {
            float v;
            std::memcpy(&v, at(ram, a), 4);
            return v;
        }
        State load(const uint8_t *ram)
        {
            State s;
            get(ram, g_state, &s, sizeof s);
            return s;
        }
        void store(uint8_t *ram, const State &s) { put(ram, g_state, &s, sizeof s); }
        State stateOf(const uint8_t *ram, uint32_t p)
        {
            State s;
            get(ram, areaOf(p), &s, sizeof s);
            return s;
        }
        bool joined(const State &s) { return s.magic == kMagic && s.active; }
        Shared loadShared(uint8_t *ram)
        {
            Shared h;
            get(ram, kShared, &h, sizeof h);
            if (h.magic != kMagic)
                h = Shared{}, h.magic = kMagic;
            return h;
        }
        void storeShared(uint8_t *ram, const Shared &h) { put(ram, kShared, &h, sizeof h); }

        // A routine run on a copy of the context; its v0 in *result. It is reached as a call reaches it (the port's
        // override first: the native graphics and textures), except the ones hooked here: their originals.
        bool call(Runtime *rt, uint8_t *ram, const R5900Context *ctx, uint32_t address, std::initializer_list<uint32_t> ints,
                  std::initializer_list<float> floats, uint32_t *result = nullptr)
        {
            bool isOverride = false;
            RecompiledFunction routine = address == kDraw         ? g_draw
                                         : address == kStep       ? g_step
                                         : address == kDrawShadow ? g_shadow
                                         : address == kWear       ? g_wear
                                                                  : rt->functions.callTarget(address, isOverride);
            if (!routine)
                return false;
            R5900Context c = *ctx;
            int reg = 4;
            for (const uint32_t a : ints)
                c.r[reg++].ud[0] = uint64_t(int64_t(int32_t(a)));
            int f = 12;
            for (const float v : floats)
                c.f[f++] = v;
            c.r[31].ud[0] = kReturnSentinel;
            c.pc = address;
            c.leaving = false;
            routine(ram, &c, rt);
            if (result)
                *result = c.r[2].uw[0];
            return c.pc == kReturnSentinel && !c.leaving;
        }

        void wrf(uint8_t *ram, uint32_t a, float v) { std::memcpy(at(ram, a), &v, 4); }
        void wr32(uint8_t *ram, uint32_t a, uint32_t v) { std::memcpy(at(ram, a), &v, 4); }
        int16_t rd16s(const uint8_t *ram, uint32_t a)
        {
            int16_t v;
            std::memcpy(&v, at(ram, a), 2);
            return v;
        }

        // A map part's frame turned as MoveChara turns it (k quarter turns; 3 is -1).
        void turn(uint8_t *ram, const R5900Context *ctx, Runtime *rt, uint32_t frame, int k)
        {
            if (k > 3)
                k -= 3;
            if (k == 3)
                k = -1;
            const float angle = rdf(ram, kPi) * static_cast<float>(k) * -90.0f / 180.0f;
            call(rt, ram, ctx, kFrameSetRotation, {frame}, {0.0f, angle, 0.0f});
        }
        // The frame's polygons in the box, added to the buffer.
        void pick(uint8_t *ram, const R5900Context *ctx, Runtime *rt, uint32_t frame, uint32_t box, uint32_t &count)
        {
            if (count >= kPolyMax)
                return;
            uint32_t n = 0;
            call(rt, ram, ctx, kPickUpNearPoly, {frame, g_polys + count * kPolySize, box}, {}, &n);
            count += n;
        }

        // MoveChara's collision: from `pos`, `move` (y: the fall) as far as walls let; true on the ground.
        bool collide(uint8_t *ram, const R5900Context *ctx, Runtime *rt, float (&pos)[3], const float (&move)[3])
        {
            const uint32_t map = rd32(ram, kDungeonMap);
            if (!map || !rd32(ram, kCollisionOn))
            {
                for (int i = 0; i < 3; ++i)
                    pos[i] += move[i];
                return false;
            }
            const uint32_t at = g_scratch, step = g_scratch + 0x10u, out = g_scratch + 0x20u, box = g_scratch + 0x30u,
                           info = g_scratch + 0x50u;
            fill(ram, g_scratch, 0, 0x150u);
            for (int i = 0; i < 3; ++i)
            {
                wrf(ram, at + i * 4u, pos[i]);
                wrf(ram, step + i * 4u, move[i]);
            }
            wrf(ram, at + 12u, 1.0f);
            wrf(ram, box, pos[0] + 20.0f), wrf(ram, box + 4u, pos[1] + 20.0f), wrf(ram, box + 8u, pos[2] + 20.0f);
            wrf(ram, box + 16u, pos[0] - 20.0f), wrf(ram, box + 20u, pos[1] - 40.0f), wrf(ram, box + 24u, pos[2] - 20.0f);
            auto word = [&](uint32_t index) { return rd32(ram, map + index * 4u); };
            uint32_t count = 0;
            const bool generated = word(0x2F7Bu) == 1u; // a random floor: a 20 x 20 grid of 160-unit tiles
            if (generated)
            {
                for (uint32_t r = 0; r < 20u; ++r)
                    for (uint32_t c = 0; c < 20u; ++c)
                    {
                        const uint32_t tile = c + r * 20u;
                        const int32_t part = static_cast<int32_t>(word(tile * 4u + 0x2714u));
                        const uint32_t frame = part == -1 ? 0u : word(static_cast<uint32_t>(part) * 0x74u + 0x127u);
                        // MoveChara takes the tiles within 240 of Toan (+0x2716: each tile's distance from him, kept
                        // by the map); the second player's: within 240 of it.
                        const float tx = static_cast<float>(c) * 160.0f - pos[0], tz = static_cast<float>(r) * 160.0f - pos[2];
                        if (!frame || !(tx * tx + tz * tz <= 240.0f * 240.0f))
                            continue;
                        const int quarter = part == -1 ? 0 : rd16s(ram, map + (static_cast<uint32_t>(part) * 0x74u + 0x128u) * 4u);
                        turn(ram, ctx, rt, frame, static_cast<int32_t>(word(tile * 4u + 0x2715u)) + quarter);
                        call(rt, ram, ctx, kFrameSetPosition, {frame}, {static_cast<float>(c) * 160.0f, 0.0f, static_cast<float>(r) * 160.0f});
                        pick(ram, ctx, rt, frame, box, count);
                    }
            }
            else
            {
                for (uint32_t part = 0; word(part * 0x74u + 400u) != 0u && part < 4096u; ++part)
                {
                    const uint32_t frame = word(part * 0x74u + 0x127u);
                    if (!frame)
                        continue;
                    turn(ram, ctx, rt, frame,
                         static_cast<int>(rdf(ram, map + (part * 0x74u + 0x180u) * 4u)) +
                             rd16s(ram, map + (part * 0x74u + 0x128u) * 4u));
                    call(rt, ram, ctx, kFrameSetPositionV, {frame, map + (part * 0x74u + 0x168u) * 4u}, {});
                    pick(ram, ctx, rt, frame, box, count);
                }
            }
            for (uint32_t i = 0; i < 0x18u; ++i) // the floor's objects
                if (word(i * 0x10u + 0x2D98u))
                {
                    const uint32_t frame = word(0x2F1Bu);
                    call(rt, ram, ctx, kFrameSetPositionV, {frame, map + (i * 0x10u + 0x2D9Cu) * 4u}, {});
                    pick(ram, ctx, rt, frame, box, count);
                }
            if (count < kPolyMax)
                call(rt, ram, ctx, kCreateCollision, {map, g_polys, box, count}, {}, &count);
            if (!generated && count < kPolyMax)
                call(rt, ram, ctx, kAddCollision, {rd32(ram, kMapField), g_polys, count, box}, {}, &count);
            if (count > kPolyMax)
                count = kPolyMax;
            const uint32_t dinfo = rd32(ram, kDungeonInfo);
            const uint32_t flags = dinfo && rd8(ram, dinfo + 4u) == 5u ? 8u : 1u;
            call(rt, ram, ctx, kMoveCheck, {at, step, out, info, g_polys, count, flags}, {});
            for (int i = 0; i < 3; ++i)
                pos[i] = rdf(ram, out + i * 4u);
            return rd32(ram, info) != 0u;
        }

        bool freePlay(const uint8_t *ram)
        {
            return static_cast<int32_t>(rd32(ram, kMainMode)) == 3 && static_cast<int32_t>(rd32(ram, kBtGameMode)) == 1 &&
                   rd32(ram, kBtEventMode) == 0u &&
                   (rd32(ram, kGameTask) == 0u || rd32(ram, kGameTask) == kFallTask || rd32(ram, kGameTask) == kHeldTask ||
                    rd32(ram, kGameTask) == kRisingTask);
        }

        // One frame of the second player: spawn beside player 1, walk with the d-pad or the left stick, relative to
        // the camera (up: away from it).
        // Healing as Toan's. The floor's heal zones and healing water (HealingWater, from CheckHealZone and
        // CheckHealingWater at his place) fill his life in about ten frames, its sound as it starts; Square uses the quick
        // item the HUD shows (usedActiveItem: food's life from ITEM_LIST, DelActiveItem taking one).
        constexpr uint32_t kSoundPlay = 0x0015A6B0u;     // SndSePlay(sound, -1, 0)
        constexpr uint32_t kHealEffectOn = 0x01EC5050u;  // the heal effect (CHealEffect 0x1EC4B40, drawn at Toan) playing
        constexpr uint32_t kHealSound = 0x1B8u, kItemSound = 0x13u;
        constexpr uint32_t kActiveItems = 0x01EC7870u;   // CActiveItemPack: the quick slot shown (1-3)
        constexpr uint32_t kItemList = 0x0027D0A0u;      // ITEM_LIST: 0x14 bytes an item from 0x51
        constexpr uint32_t kDelActiveItem = 0x01DBF9D0u; // DelActiveItem(slot) (DUN)
        constexpr uint32_t kSelect = 1u << 0;            // the pad's Select: player 2's next character
        constexpr uint32_t kSquare = 1u << 15;           // the pad's Square (the game's 0x80, as Toan uses the item)
        constexpr int kGrid = 20;                        // the floor's 20 x 20 parts of 160
        int32_t rd32s(const uint8_t *ram, uint32_t a) { return static_cast<int32_t>(rd32(ram, a)); }
        bool healingAt(const uint8_t *ram, float x, float y, float z)
        {
            const uint32_t map = rd32(ram, kDungeonMap) & bozo::kRamMask;
            if (!map)
                return false;
            auto part = [&](int gx, int gz) -> uint32_t {
                const int32_t i = rd32s(ram, map + 0x9C50u + static_cast<uint32_t>(gx + gz * kGrid) * 16u);
                return i == -1 ? 0u : map + static_cast<uint32_t>(i) * 0x1D0u;
            };
            // CheckHealZone: the zone of the part they stand on, under its top.
            const int gx = static_cast<int>((x + 80.0f) / 160.0f), gz = static_cast<int>((z + 80.0f) / 160.0f);
            if (gx >= 0 && gx < kGrid && gz >= 0 && gz < kGrid)
                if (const uint32_t p = part(gx, gz); p && rd32(ram, p + 0x638u))
                {
                    const float cx = rdf(ram, p + 0x620u) + gx * 160.0f, top = rdf(ram, p + 0x624u), cz = rdf(ram, p + 0x628u) + gz * 160.0f;
                    const float w = rdf(ram, p + 0x630u) / 2.0f, d = rdf(ram, p + 0x634u) / 2.0f;
                    if (!(x < cx - w || cx + w < x || z < cz - d || cz + d <= z || top <= y))
                        return true;
                }
            // CheckHealingWater: the nearest part with water (its 16 x 16 first), inside its box, under its surface.
            float best = 160.0f;
            uint32_t water = 0u;
            int wx = 0, wz = 0;
            for (int j = 0; j < 16; ++j)
                for (int i = 0; i < 16; ++i)
                    if (const uint32_t p = part(i, j); p && rd32(ram, p + 0x520u))
                    {
                        const float dx = x - i * 160.0f, dy = y - rdf(ram, p + 0x534u), dz = z - j * 160.0f;
                        const float dist = std::sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist < best)
                            best = dist, water = p, wx = i, wz = j;
                    }
            if (!water)
                return false;
            const float ox = wx * 160.0f, oz = wz * 160.0f;
            return !(x < ox + rdf(ram, water + 0x530u) || ox + rdf(ram, water + 0x560u) <= x || z < oz + rdf(ram, water + 0x538u) ||
                     oz + rdf(ram, water + 0x568u) <= z || rdf(ram, water + 0x534u) <= y);
        }
        // Statuses as Toan's (UserStatus + char * 4 + 0x42C8): a monster's blow gives them (BtCheckDamageProc), an amulet
        // in a quick slot wards one off (its charge used), BtSetStatusErr sets them, motionDrive times them out. Frozen: no
        // control for 300 frames; goo: half speed; poison: 4 % of their life every 180 frames; kStrong (the stamina
        // drink's): attack and defence doubled for 1800 frames. The curse only locks the battle menu's weapons: not theirs.
        constexpr uint32_t kFrozen = 4u, kStrong = 8u, kPoison = 0x10u, kGoo = 0x40u;
        constexpr uint32_t kStatusSound = 0x6Bu;
        void afflict(uint8_t *ram, const R5900Context *ctx, Runtime *rt, State &s, uint32_t what)
        {
            const auto sound = [&] { call(rt, ram, ctx, kSoundPlay, {kStatusSound, 0xFFFFFFFFu, 0u}, {}); };
            if (what == kGoo && !(s.ailments & 0x1Cu))
                s.ailments |= kGoo, sound();
            else if (what == kPoison && !(s.ailments & 0x0Cu))
                s.ailments = (s.ailments | kPoison) & ~kGoo, sound();
            else if (what == kStrong && !(s.ailments & kFrozen))
                s.ailments |= kStrong, s.ailTime = 1800;
            else if (what == kFrozen)
                s.ailments = (s.ailments | kFrozen) & ~0x58u, s.ailTime = 300, sound();
        }
        // CheckActItemSlot: an amulet in a quick slot takes the status instead, a charge used (the last empties it).
        bool warded(uint8_t *ram, const R5900Context *ctx, Runtime *rt, uint32_t status, uint32_t amulet)
        {
            for (uint32_t i = 0; i < 3u; ++i)
                if (static_cast<uint16_t>(rd16s(ram, status + 0x4362u + i * 2u)) == amulet)
                {
                    const uint32_t charge = status + 0x8B14u + i * 4u;
                    const int32_t left = rd32s(ram, charge) - 1;
                    put(ram, charge, &left, 4);
                    if (left < 1)
                        call(rt, ram, ctx, kDelActiveItem, {i + 1u}, {});
                    return true;
                }
            return false;
        }
        // A Revival Powder in a quick slot, taken (as MoveChara takes it for the player): true if there was one.
        bool revival(uint8_t *ram, const R5900Context *ctx, Runtime *rt, uint32_t status)
        {
            for (uint32_t i = 0; i < 3u; ++i)
                if (static_cast<uint16_t>(rd16s(ram, status + 0x4362u + i * 2u)) == kRevivalPowder)
                {
                    call(rt, ram, ctx, kDelActiveItem, {i + 1u}, {});
                    return true;
                }
            return false;
        }
        // Player 1 stands: free play (or getting up) with life left, not held down.
        bool oneStands(const uint8_t *ram)
        {
            const uint32_t status = rd32(ram, kDungeonInfo);
            if (!status || rd32(ram, kGameTask) != 0u)
                return false;
            const int32_t chara = static_cast<int8_t>(rd8(ram, status + 4u));
            return rd16s(ram, status + static_cast<uint32_t>(chara) * 2u + 0x12u) > 0;
        }
        // A standing player other than `except` (0: player 1) within kReviveRange of x, z.
        bool standingBeside(const uint8_t *ram, uint32_t except, float x, float z)
        {
            const auto near = [&](float px, float pz) { return (px - x) * (px - x) + (pz - z) * (pz - z) <= kReviveRange * kReviveRange; };
            if (except != 0u && oneStands(ram) && near(rdf(ram, kCharaMain + 0x10u), rdf(ram, kCharaMain + 0x18u)))
                return true;
            for (uint32_t p = 1; p < kPlayers; ++p)
            {
                const State o = stateOf(ram, p);
                if (p != except && joined(o) && !o.down && !o.rising && o.life > 0 && near(o.x, o.z))
                    return true;
            }
            return false;
        }
        // Any player still standing but player 1.
        bool othersStand(const uint8_t *ram)
        {
            for (uint32_t p = 1; p < kPlayers; ++p)
            {
                const State o = stateOf(ram, p);
                if (joined(o) && !o.down && o.life > 0)
                    return true;
            }
            return false;
        }

        // The blow of the sphere: its statuses, on one roll of 100 (BtCheckDamageProc's order).
        void blowStatuses(uint8_t *ram, const R5900Context *ctx, Runtime *rt, State &s, uint32_t status, uint32_t flags)
        {
            s.seed = s.seed * 1103515245u + 12345u;
            const uint32_t roll = (s.seed >> 16) % 100u;
            if ((flags & 0x1000u) && roll < 65u)
                afflict(ram, ctx, rt, s, kStrong);
            if (flags & 0x100000u)
                afflict(ram, ctx, rt, s, kFrozen);
            if ((flags & 0x100u) && roll < 65u && !warded(ram, ctx, rt, status, 0x84u))
                afflict(ram, ctx, rt, s, kFrozen);
            if ((flags & 0x200u) && roll < 65u && !(s.ailments & kPoison) && !warded(ram, ctx, rt, status, 0x87u))
                afflict(ram, ctx, rt, s, kPoison);
            if ((flags & 0x800u) && roll < 65u && !(s.ailments & kGoo) && !warded(ram, ctx, rt, status, 0x86u))
                afflict(ram, ctx, rt, s, kGoo);
        }

        void heal(uint8_t *ram, const R5900Context *ctx, Runtime *rt, State &s, uint32_t status, int32_t lifeMax, bool item)
        {
            if (s.down || s.rising)
                return; // knocked out: up again first
            if (s.life < lifeMax && healingAt(ram, s.x, s.y, s.z))
            {
                if (!s.healing && !rd32(ram, kHealEffectOn))
                    call(rt, ram, ctx, kSoundPlay, {kHealSound, 0xFFFFFFFFu, 0u}, {});
                s.life = std::min(lifeMax, s.life + std::max(1, lifeMax / 10));
                s.healing = 1u;
            }
            else
                s.healing = 0u;
            if (!item || s.swing || s.hurt || (s.ailments & kFrozen))
                return; // frozen: the game takes no item either (0x1DC4518)
            const int32_t slot = rd32s(ram, kActiveItems);
            if (slot < 1 || slot > 3)
                return;
            const uint32_t at = status + 0x4360u + static_cast<uint32_t>(slot) * 2u;
            const uint32_t id = static_cast<uint16_t>(rd16s(ram, at));
            if (rd16s(ram, at + 6u) < 1 || id < 0x51u || id == 0xFFFFu)
                return;
            // Whether it does anything (checkItemUsed): food at less than full life, a cure for a status they have.
            bool usable = false;
            switch (id)
            {
            case 0xAAu: case 0x9Bu: case 0x95u: case 0x94u: usable = s.life < lifeMax; break;
            case 0x9Au: usable = (s.ailments & 0x74u) != 0u; break;
            case 0x99u: usable = (s.ailments & kGoo) != 0u; break;
            case 0x97u: usable = (s.ailments & kPoison) != 0u; break;
            case 0x96u: usable = true; break;
            default: break; // water (they have no thirst), the amulets, the rest
            }
            if (!usable)
                return;
            // What it does (usedActiveItem).
            const uint32_t entry = kItemList + (id - 0x51u) * 0x14u;
            const uint32_t kind = static_cast<uint16_t>(rd16s(ram, entry + 8u)), flags = rd32(ram, entry + 4u);
            if (id == 0xAAu)
                s.life = std::min(lifeMax, s.life + 200);
            else if ((kind & 4u) && (flags & 0x40u))
                s.life = std::min(lifeMax, s.life + rd16s(ram, entry + 10u));
            if (id != 0xAAu && (kind & 1u))
            {
                if (flags & 0x1000u)
                    afflict(ram, ctx, rt, s, kStrong), call(rt, ram, ctx, kSoundPlay, {0x6Fu, 0xFFFFFFFFu, 0u}, {});
                if (((flags & 0x20000u) && (s.ailments & kGoo)) || ((flags & 0x8000u) && (s.ailments & kPoison)) || (flags & 0x3C000u))
                    s.ailments = 0u, s.ailTime = 0;
            }
            call(rt, ram, ctx, kSoundPlay, {kItemSound, 0xFFFFFFFFu, 0u}, {});
            call(rt, ram, ctx, kDelActiveItem, {static_cast<uint32_t>(slot)}, {});
        }

        // And they stop monsters as Toan does (MoveCheck2, in each monster's Step, called directly: no hook): a monster
        // that came within its radius and 6 of them, below their head (18 up), is put back on that edge.
        constexpr uint32_t kMonsterMoveCheck = 0x001DC820u; // CMonstorUnit::MoveCheck(pos, move, lockedOn)
        void keepOut(uint8_t *ram, const State &s)
        {
            const uint32_t unit = rd32(ram, kMonsterUnit) & bozo::kRamMask;
            if (!unit || s.down || s.rising)
                return;
            for (uint32_t i = 0; i < kMonsters; ++i)
            {
                if (rd32(ram, unit + 0x1E3D0u + i * 400u) != 2u || !rd16s(ram, unit + 0x1E4A4u + i * 400u))
                    continue; // not up and about (MoveCheck's test)
                const uint32_t at = unit + 0x1FCE0u + i * 0x3510u;
                const float mx = rdf(ram, at), my = rdf(ram, at + 4u), mz = rdf(ram, at + 8u);
                const float edge = rdf(ram, unit + 0x1E414u + i * 400u) + 6.0f;
                const float dx = mx - s.x, dz = mz - s.z, d = std::sqrt(dx * dx + dz * dz);
                if (!(d < edge) || !(my < s.y + 18.0f) || !(edge > 0.0f))
                    continue;
                if (d > 0.001f)
                    wrf(ram, at, s.x + dx / d * edge), wrf(ram, at + 8u, s.z + dz / d * edge);
                else
                    wrf(ram, at, s.x + std::sin(s.yaw) * edge), wrf(ram, at + 8u, s.z + std::cos(s.yaw) * edge);
            }
        }


        // Their own character: when it is not the one player 1 plays, its model and its weapon, loaded as the dungeon
        // loads Toan's (LoadChara2, LoadWeapon2: the file, CCharacter::LoadPackData2 / 3's ReadInfo from it), into a
        // pool of their own (a CDataAlloc2 over their region, past the console's RAM), the files read into their
        // region's top. The textures: the manager has 0x48 groups, few free, so each kind (body, weapon, effect) is
        // loaded into a staging group (kStaging) and its records then parked under a number of that player's, which no
        // ReloadTexture asks for; each draw takes them back into the staging group for its ReloadTexture, then parks
        // them again. The game's floors renew the manager's records: records not theirs where they were parked (or a
        // block's head gone) load it again; so do another character or weapon.
        constexpr uint32_t kBodyPool = 0x01F066D0u;      // the floor's CDataAlloc2 (the monsters'): base, 0, used, size
        constexpr uint32_t kCharaCtor = 0x00143530u, kCharaInit = 0x001399D0u;
        constexpr uint32_t kLoadFile = 0x0013F360u;      // LoadFile(path, buffer, int *size)
        // LoadFile2 stops the game for a buffer past the console's 32 MB, its address taken as signed: theirs is given
        // as its KSEG0 view (the same RAM), which passes.
        uint32_t kseg0(uint32_t at) { return at | 0x80000000u; }
        // CCharacter::LoadPackData3(pack, config, pool, textures, pool, keep textures, vertex type): LoadPackData2's
        // ReadInfo (it passes keep 0), reached here as the weapon's is (LoadPackData2 is in ReadInfo's audited span).
        constexpr uint32_t kLoadPack3 = 0x00139890u;
        constexpr uint32_t kDeleteTextures = 0x00133700u; // CTextureManager::DeleteTextureBlock(group)
        constexpr uint32_t kTexAnimeInit = 0x001670D0u, kSetTexAnimes = 0x00137FF0u;
        constexpr uint32_t kFrameAttr = 0x00127D40u, kSetAttr = 0x00128B50u;
        constexpr uint32_t kSearchFrame = 0x00128700u, kSetReference = 0x00128180u;
        constexpr uint32_t kWeaponNames = 0x001B73B0u;   // BtGetWeaponNamePath3(pack name, config name, weapon)
        constexpr uint32_t kCharaFiles = 0x00293BD0u;    // charaFile: "01d", "04b", ... by character
        constexpr uint32_t kBaseCfg = 0x01DC3168u, kHandFrame = 0x01DC30E0u; // DUN: "base.cfg", "weapon"
        constexpr int16_t kStaging[3] = {0x41, 0x42, 0x43}; // body, weapon, effect: groups no floor loads
        constexpr uint32_t kRecords = kTextureManager + 0x10F8u, kRecordSize = 0x50u, kRecordCount = 0xC4u;
        constexpr uint32_t kBodyMagic = 0x48433250u;     // "P2CH"
        constexpr uint32_t kTexAnimes = 0x40u, kTexAnimeSize = 0x58u; // as LoadChara2 gives Toan (0x1F05040)
        // Their weapon's effect (MainChara_Effect's for the player: Goro's wave, Ungaga's and Ruby's shots, Osmond's
        // muzzle flash): a CSHOT_EFFECT, its BT_SHOT_EFFECT (its file's name first) by character and element.
        constexpr uint32_t kEffectSize = 0xA160u;
        constexpr uint32_t kEffectCtor = 0x00143680u, kEffectInit = 0x001AE440u;
        constexpr uint32_t kEffectEntry = 0x001AD260u;   // CSHOT_EFFECT::Entry2(BT_SHOT_EFFECT *, file, textures, pool, n)
        constexpr uint32_t kMainEffectPtr = 0x01DBA060u; // DUN: Get_Main_EffectPtr(character, element)
        // The block: its head (magic, character, weapon), the body, its texture animations, the weapon, a frame
        // attribute, names, the effect; the packs' data after it.
        constexpr uint32_t kBlockBody = 0x10u, kBlockAnimes = kBlockBody + kSize;
        constexpr uint32_t kBlockWeapon = kBlockAnimes + kTexAnimes * kTexAnimeSize, kBlockAttr = kBlockWeapon + kSize;
        constexpr uint32_t kBlockNames = kBlockAttr + 0x80u, kBlockEffect = kBlockNames + 0x100u;
        constexpr uint32_t kBlockSize = kBlockEffect + kEffectSize;
        constexpr uint32_t kFileRoom = 0x00240000u;      // the largest file (Xiao's, 0x218220) and some
        constexpr uint32_t kDataRoom = 0x00040000u;      // past the body's data (about its file's size): weapon, effect
        static_assert(2u * kFileRoom <= kFilesSize && kBlockSize + kFileRoom * 5u / 4u + kDataRoom < kPoolSize);

        // Their texture records of one kind, parked: a group number of theirs, past the manager's.
        int16_t parked(uint32_t p, uint32_t kind) { return static_cast<int16_t>(0x100u + p * 4u + kind); }
        uint32_t recordGroup(const uint8_t *ram, uint32_t record) { return static_cast<uint16_t>(rd16s(ram, record)); }
        // The records of group `from` given group `to`; the first one's address.
        uint32_t retag(uint8_t *ram, int16_t from, int16_t to)
        {
            uint32_t first = 0u;
            for (uint32_t i = 1; i < kRecordCount; ++i)
            {
                const uint32_t record = kRecords + i * kRecordSize;
                if (rd16s(ram, record) != from)
                    continue;
                put(ram, record, &to, 2);
                if (!first)
                    first = record;
            }
            return first;
        }
        // A ReloadTexture of the staging group even when it is the current one (another player's were just sent).
        void sendStaging(uint8_t *ram, const R5900Context *ctx, Runtime *rt, uint32_t kind);

        uint32_t weaponOf(const uint8_t *ram, uint32_t status, uint32_t character)
        {
            const int8_t slot = static_cast<int8_t>(rd8(ram, status + character + 0x4340u));
            return static_cast<uint16_t>(rd16s(ram, status + character * 0xAA8u + static_cast<uint32_t>(slot) * 0xF8u + 0x450Cu));
        }
        // Their WEAPON_HAVE (+4 its attack).
        uint32_t weaponHave(const uint8_t *ram, uint32_t status, uint32_t character)
        {
            const int8_t slot = static_cast<int8_t>(rd8(ram, status + character + 0x4340u));
            return status + character * 0xAA8u + static_cast<uint32_t>(slot) * 0xF8u + 0x450Cu;
        }

        // Their weapon wears as the player's does, by the game's own routine: UserStatus+4 and NowWeaponHave are the
        // character's for the call (its stats as SetWeaponAttachStatus builds them), then player 1's again. What it does
        // is the game's: the WHP, its warnings, a repair powder used, a broken weapon given up (their model then loads
        // the next one). Kept from player 1's: the character's weapon is the party's, so as player 1's own character
        // (the same weapon) it is the player's routine, SwordDmgCheck1 (player 1's weapon model too).
        constexpr uint32_t kNowWeaponHave = 0x002A34F4u; // WEAPON_HAVE *: the player's weapon's stats
        constexpr uint32_t kAttachStatus = 0x00225AA0u;  // SetWeaponAttachStatus(WEAPON_HAVE *)
        constexpr uint32_t kSwordDmgCheck = 0x01DB9B30u; // DUN: SwordDmgCheck1(amount, extra)
        constexpr uint32_t kZone = 0x8B10u;              // UserStatus: the Limited Zone (-1 none, 0-5 one character, 10, 11)
        void wr16(uint8_t *ram, uint32_t a, int16_t v) { std::memcpy(at(ram, a), &v, 2); }
        int32_t playerChara(const uint8_t *ram, uint32_t status)
        {
            return static_cast<int8_t>(rd8(ram, status + 4u));
        }
        // DC_PROBE_COOP=1: their weapons' wear and ABS, as they are counted.
        uint32_t frameOf(Runtime *rt) { return static_cast<uint32_t>(rt->port->libraries().framesEnded); }
        bool probe()
        {
            static const bool on = std::getenv("DC_PROBE_COOP") != nullptr;
            return on;
        }
        void wearAs(uint8_t *ram, const R5900Context *ctx, Runtime *rt, uint32_t character, float amount, uint32_t extra)
        {
            const uint32_t status = rd32(ram, kDungeonInfo);
            if (!status || character > 5u)
                return;
            const uint8_t was = rd8(ram, status + 4u);
            const uint32_t now = rd32(ram, kNowWeaponHave);
            wr8(ram, status + 4u, static_cast<uint8_t>(character));
            wr32(ram, kNowWeaponHave, kWearCopy);
            fill(ram, kWearCopy, 0, 0xF8u);
            call(rt, ram, ctx, kAttachStatus, {kWearCopy}, {});
            const uint32_t have = weaponHave(ram, status, character);
            const float before = rdf(ram, have + 0x10u);
            call(rt, ram, ctx, kWear, {extra}, {amount});
            if (probe())
                std::fprintf(stderr, "[dc:coop] wear: character %u weapon 0x%x WHP %.2f -> %.2f (amount %.2f, extra %d)\n", character,
                             static_cast<uint16_t>(rd16s(ram, have)), before, rdf(ram, have + 0x10u), amount, static_cast<int32_t>(extra));
            wr8(ram, status + 4u, was);
            wr32(ram, kNowWeaponHave, now);
        }
        // A shot of theirs, as the character's routine wears the player's weapon for it (BattleActionPlay_Jinn 1,
        // _Ruby 0.8 / 1.2 / 1.8, _Ozumond 0.5 a bullet, UngagaKey_Play 0.8 a shot, GoroKey_Play 2 a smash; extra 0).
        void wearShot(uint8_t *ram, const R5900Context *ctx, Runtime *rt, uint32_t character, float amount)
        {
            const uint32_t status = rd32(ram, kDungeonInfo);
            if (!status)
                return;
            if (playerChara(ram, status) == static_cast<int32_t>(character))
                call(rt, ram, ctx, kSwordDmgCheck, {0u}, {amount});
            else
                wearAs(ram, ctx, rt, character, amount, 0u);
        }

        // Their blows: CheckDmg wears the player's weapon for each one that lands (SwordDmgCheck1, called at 0x1DAE9C
        // and 0x1DB390). The sphere that landed (CheckDmg's s1, which SwordDmgCheck1 keeps at sp+0x20; or its s6) has
        // its character at +0x58: another than player 1's is another player's, and wears their weapon. SwordDmgCheck1 is
        // then told nothing broke (what it does then is for player 1's weapon model).
        void wearHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            const uint32_t status = rd32(ram, kDungeonInfo), col = rd32(ram, kNowColData);
            if (enabled() && status && col && callerAt(ctx) == 0x01DB9BC4u && rt->functions.generated(kDunResident))
            {
                const uint32_t sp = ctx->r[29].uw[0];
                const Caller checked = callerOf(ctx, 1); // CheckDmg, as a native routine: it tells the sphere
                const uint32_t outer = checked.native ? checked.at : rd32(ram, sp + 0x30u);
                const uint32_t at = checked.native         ? checked.told[0]
                                    : outer == 0x001DAE9Cu ? rd32(ram, sp + 0x20u)
                                    : outer == 0x001DB390u ? ctx->r[22].uw[0]
                                                           : 0xFFFFFFFFu;
                const int32_t kind = at < 0x10000u ? static_cast<int32_t>(rd32(ram, col + at + 0x58u)) : -1;
                if (kind >= 0 && kind < 6 && kind != playerChara(ram, status))
                {
                    wearAs(ram, ctx, rt, static_cast<uint32_t>(kind), ctx->f[12], ctx->r[4].uw[0]);
                    ctx->r[2].ud[0] = 0u;
                    ctx->pc = ctx->r[31].uw[0];
                    return;
                }
            }
            g_wear(ram, ctx, rt);
        }

        // Their kills: CheckDmg counts one at AddKills (returning to 0x1DC484: its s5 the monster unit, s3 the landed
        // sphere's character, which it keeps as the killer); at the monster's end the game's Step gives the player's
        // weapon ABS if the killer is the player's character. Another character's kill gives that character's weapon the
        // same, now: none for a default weapon (or the Serpent Sword before its story flag), the monster's ABS (doubled
        // in a unit that doubles it, times 1.2 for one so marked), up to the weapon's next level (its message), or taken
        // away in the Limited Zone that drains ABS (10).
        constexpr uint32_t kCheckDefault = 0x001BE4B0u, kMaxExp = 0x00232080u, kGameFlag = 0x00158200u;
        constexpr uint32_t kItemMessage = 0x001D1000u, kSaveData = 0x002A250Cu, kAbsBonus = 0x002A1AF8u;
        void killHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            const Caller from = callerOf(ctx); // (a native CheckDmg tells both)
            const uint32_t returnTo = from.at, unit = from.native ? from.told[0] : ctx->r[21].uw[0];
            const int32_t kind = static_cast<int32_t>(from.native ? from.told[1] : ctx->r[19].uw[0]);
            g_addKills(ram, ctx, rt);
            const uint32_t status = rd32(ram, kDungeonInfo);
            if (!enabled() || returnTo != 0x001DC484u || !status || kind < 0 || kind > 5 || kind == playerChara(ram, status) ||
                !rt->functions.generated(kDunResident))
                return;
            const uint32_t have = weaponHave(ram, status, static_cast<uint32_t>(kind));
            const int16_t id = rd16s(ram, have);
            uint32_t notDefault = 0u, flag = 1u, maximum = 0u, message = 0u;
            call(rt, ram, ctx, kCheckDefault, {status, static_cast<uint32_t>(kind)}, {}, &notDefault);
            if (id == 0x10C)
                call(rt, ram, ctx, kGameFlag, {rd32(ram, kSaveData), 0x30u}, {}, &flag);
            if (!notDefault || !flag)
                return;
            call(rt, ram, ctx, kMaxExp, {have}, {}, &maximum);
            const int32_t most = static_cast<int32_t>(maximum);
            const uint32_t monster = rd32(ram, unit + 0x90u);
            int32_t reward = static_cast<int32_t>(rd32(ram, unit + monster * 400u + 0x1E480u));
            if (rd32(ram, unit + 0x44u))
                reward <<= 1;
            if (rd32(ram, unit + monster * 0x510u + 0x55754u) & 0x2000u)
                reward = static_cast<int32_t>(static_cast<float>(reward) * rdf(ram, kAbsBonus));
            const int16_t abs = rd16s(ram, have + 0x14u);
            if (probe())
                std::fprintf(stderr, "[dc:coop] kill: character %d weapon 0x%x ABS %d + %d (next level at %d)\n", kind,
                             static_cast<uint16_t>(id), abs, reward, most);
            if (static_cast<int32_t>(rd32(ram, status + kZone)) == 10)
            {
                const int16_t left = static_cast<int16_t>(abs - static_cast<int16_t>(reward));
                wr16(ram, have + 0x14u, left < 1 ? int16_t(0) : left);
            }
            else if (abs < most)
            {
                if (abs + reward < most)
                    wr16(ram, have + 0x14u, static_cast<int16_t>(abs + reward));
                else
                {
                    wr16(ram, have + 0x14u, static_cast<int16_t>(most));
                    call(rt, ram, ctx, kItemMessage, {static_cast<uint32_t>(static_cast<int32_t>(id))}, {}, &message);
                    wr32(ram, 0x01EA769Cu, message);
                    wr32(ram, 0x01EA76A4u, static_cast<uint32_t>(static_cast<int32_t>(rd16s(ram, have + 2u))));
                    wr32(ram, 0x01EA76B4u, 0x96u), wr32(ram, 0x01EA7694u, 0x1E0u), wr32(ram, 0x01EA76ACu, 0u);
                }
            }
        }

        // The player whose block it is.
        uint32_t ownerOf(uint32_t block) { return (block - kRegions) / kRegionSize + 1u; }
        // Their loaded body (0: none, or no longer there: its head, or its records renewed by the game).
        uint32_t bodyOf(const uint8_t *ram, const State &s)
        {
            if (!s.block || rd32(ram, s.block) != kBodyMagic || rd32(ram, s.block + 4u) != s.blockChara)
                return 0u;
            const uint32_t p = ownerOf(s.block);
            for (uint32_t kind = 0; kind < 3u; ++kind)
                if (s.records[kind] && (recordGroup(ram, s.records[kind]) != static_cast<uint16_t>(parked(p, kind)) ||
                                        !rd8(ram, s.records[kind] + 8u)))
                    return 0u;
            return s.block + kBlockBody;
        }

        // The character object they are drawn with: their body, or Toan's object (theirs is player 1's character, or
        // their own could not be loaded).
        uint32_t posed(const uint8_t *ram, const State &s)
        {
            const uint32_t b = bodyOf(ram, s);
            return b && s.blockChara == s.chara ? b : kCharaMain;
        }

        void loadPath(uint8_t *ram, uint32_t at, const char *a, const char *b, const char *c)
        {
            std::string path = std::string(a) + b + c;
            put(ram, at, path.c_str(), path.size() + 1u);
        }
        std::string guestString(const uint8_t *ram, uint32_t at)
        {
            std::string out;
            for (uint32_t i = 0; i < 0x40u && rd8(ram, at + i); ++i)
                out += static_cast<char>(rd8(ram, at + i));
            return out;
        }

        // Their texture records of every kind, gone (DeleteTextureBlock of the staging group they are taken into).
        void dropTextures(uint8_t *ram, const R5900Context *ctx, Runtime *rt, uint32_t p)
        {
            for (uint32_t kind = 0; kind < 3u; ++kind)
            {
                retag(ram, parked(p, kind), kStaging[kind]);
                call(rt, ram, ctx, kDeleteTextures, {kTextureManager, static_cast<uint32_t>(kStaging[kind])}, {});
            }
        }

        bool loadBody(uint8_t *ram, const R5900Context *ctx, Runtime *rt, State &s, uint32_t status)
        {
            const uint32_t p = g_player, block = regionOf(p), pool = g_pool, buffer = block + kPoolSize;
            dropTextures(ram, ctx, rt, p);
            s.block = 0u;
            std::memset(s.records, 0, sizeof s.records);
            const uint32_t file = rd32(ram, kCharaFiles + s.chara * 4u);
            if (!file)
                return false;
            // Their pool, empty (as a fresh pool is) after the block's head and objects.
            fill(ram, block, 0, kPoolSize);
            const uint32_t head[4] = {block, 0u, kBlockSize / 16u, kPoolSize / 16u};
            put(ram, pool, head, sizeof head);
            const uint32_t names = block + kBlockNames, sizeAt = names + 0xFCu;
            loadPath(ram, names, "dun/mainchara/c", guestString(ram, file).c_str(), ".chr");
            if (!call(rt, ram, ctx, kLoadFile, {names, kseg0(buffer), sizeAt}, {}))
                return false;
            const uint32_t bytes = rd32(ram, sizeAt);
            // Its data takes about the file's size (0.9 to 1.12 times): room for it, the weapon and the effect, or nothing
            // (the pool's Alloc stops the game when it runs out).
            if (bytes > kFileRoom || kBlockSize + bytes + bytes / 4u + kDataRoom >= kPoolSize)
                return false;
            const uint32_t body = block + kBlockBody, animes = block + kBlockAnimes, weapon = block + kBlockWeapon;
            call(rt, ram, ctx, kCharaCtor, {body}, {});
            call(rt, ram, ctx, kCharaInit, {body}, {});
            for (uint32_t i = 0; i < kTexAnimes; ++i)
                call(rt, ram, ctx, kTexAnimeInit, {animes + i * kTexAnimeSize}, {});
            call(rt, ram, ctx, kSetTexAnimes, {body, animes, kTexAnimes}, {});
            call(rt, ram, ctx, kLoadPack3, {body, buffer, kBaseCfg, pool, static_cast<uint32_t>(kStaging[0]), pool, 0u, 0u}, {});
            s.records[0] = retag(ram, kStaging[0], parked(p, 0u));
            const uint32_t root = rd32(ram, body + 0xBCu);
            if (!root)
                return dropTextures(ram, ctx, rt, p), false;
            // LoadChara2's frame attribute for the root (CFrameAttr, +0xC 1: its light).
            const uint32_t attr = block + kBlockAttr;
            call(rt, ram, ctx, kFrameAttr, {attr}, {});
            wr8(ram, attr + 0x8u, 0u), wr8(ram, attr + 0xBu, 0u), wr8(ram, attr + 0xCu, 1u);
            call(rt, ram, ctx, kSetAttr, {root, attr, 1u, 4u}, {});
            // The weapon they have equipped, on the body's "weapon" frame (EquipWeaponFrame's).
            const uint32_t id = weaponOf(ram, status, s.chara);
            call(rt, ram, ctx, kWeaponNames, {names, names + 0x40u, id}, {});
            const std::string pack = guestString(ram, names), config = guestString(ram, names + 0x40u);
            uint32_t weaponRoot = 0u;
            if (!pack.empty() && !config.empty())
            {
                loadPath(ram, names + 0x80u, "commenu/weapon/", pack.c_str(), "");
                if (call(rt, ram, ctx, kLoadFile, {names + 0x80u, kseg0(buffer), sizeAt}, {}) && rd32(ram, sizeAt) <= kFileRoom)
                {
                    call(rt, ram, ctx, kCharaCtor, {weapon}, {});
                    call(rt, ram, ctx, kCharaInit, {weapon}, {});
                    call(rt, ram, ctx, kLoadPack3, {weapon, buffer, names + 0x40u, pool, static_cast<uint32_t>(kStaging[1]), pool, 1u, 0u}, {});
                    s.records[1] = retag(ram, kStaging[1], parked(p, 1u));
                    weaponRoot = rd32(ram, weapon + 0xBCu);
                }
            }
            uint32_t hand = 0u;
            if (weaponRoot)
                call(rt, ram, ctx, kSearchFrame, {root, kHandFrame}, {}, &hand);
            if (hand)
            {
                call(rt, ram, ctx, kSetPosition, {weapon}, {0.0f, 0.0f, 0.0f});
                call(rt, ram, ctx, kSetRotation, {weapon}, {0.0f, 0.0f, 0.0f});
                call(rt, ram, ctx, kSetReference, {weaponRoot, hand}, {});
                call(rt, ram, ctx, kStep, {weapon}, {});
            }
            else
                fill(ram, weapon, 0, kSize);
            // Their weapon's effect, as MainChara_Effect enters the player's; its file after the weapon's.
            const uint32_t effect = block + kBlockEffect;
            call(rt, ram, ctx, kEffectCtor, {effect}, {});
            call(rt, ram, ctx, kEffectInit, {effect}, {});
            if (s.chara >= 2u)
            {
                const uint32_t have = weaponHave(ram, status, s.chara);
                uint32_t bt = 0u;
                call(rt, ram, ctx, kMainEffectPtr, {s.chara, rd8(ram, have + 0x16u)}, {}, &bt);
                const std::string name = bt ? guestString(ram, bt) : std::string();
                const uint32_t at = weaponRoot ? (buffer + rd32(ram, sizeAt) + 0x3Fu) & ~0x3Fu : buffer;
                if (!name.empty() && at + kFileRoom <= buffer + kFilesSize)
                {
                    loadPath(ram, names + 0xC0u, "dun/mainchara/wep_eff/", name.c_str(), ".chr");
                    if (call(rt, ram, ctx, kLoadFile, {names + 0xC0u, kseg0(at), sizeAt}, {}) && rd32(ram, sizeAt) <= kFileRoom)
                    {
                        call(rt, ram, ctx, kEffectEntry, {effect, bt, at, static_cast<uint32_t>(kStaging[2]), pool, 6u}, {});
                        s.records[2] = retag(ram, kStaging[2], parked(p, 2u));
                    }
                }
            }
            wr32(ram, block, kBodyMagic), wr32(ram, block + 4u, s.chara), wr32(ram, block + 8u, id);
            s.block = block, s.blockChara = s.chara, s.blockWeapon = id;
            return true;
        }

        // Their body for this frame: loaded when needed (not player 1's character), 0 when Toan's object stands in.
        uint32_t ensureBody(uint8_t *ram, const R5900Context *ctx, Runtime *rt, State &s)
        {
            const uint32_t status = rd32(ram, kDungeonInfo);
            if (!status)
                return 0u;
            const int8_t who = static_cast<int8_t>(rd8(ram, status + 4u));
            if (static_cast<int32_t>(s.chara) == who)
                return 0u;
            const uint32_t id = weaponOf(ram, status, s.chara);
            uint32_t body = bodyOf(ram, s);
            if (body && s.blockChara == s.chara && s.blockWeapon == id)
                return body;
            const uint32_t base = rd32(ram, kBodyPool);
            if (s.failed == s.chara + 1u && s.poolBase == base)
                return 0u;
            if (!loadBody(ram, ctx, rt, s, status))
            {
                s.block = 0u, s.failed = s.chara + 1u, s.poolBase = base;
                return 0u;
            }
            s.failed = 0u;
            return bodyOf(ram, s);
        }

        // The other characters' attacks, as their routines play them (GoroKey_Play, UngagaKey_Play, BattleActionPlay_Jinn,
        // _Ruby, _Ozumond), with player 2's button, motion time and gauge: the motion to play, when it ends, what the
        // button does. What needs their pose (the blows, the shots) strike() does as they are drawn, from s.t.
        constexpr uint32_t kSeqSound = 0x0015AF20u;      // SndSeSeqPlayStop(sound, frames, .): a sound kept playing
        constexpr uint32_t kGoroCharge = 0xDu, kGoroSmash = 0xEu, kCharged = 45;
        constexpr uint32_t kAim = 0xBu, kHold = 0xCu, kLoose = 0xDu;         // Xiao's (Ruby's and Osmond's first)
        constexpr uint32_t kRubyCharge = 0xEu, kRubyRelease = 0x10u, kRubyFull = 60;
        constexpr uint32_t kUngagaCharge = 0xDu, kUngagaShoot = 0xEu, kUngagaRest = 0xFu;
        constexpr uint32_t kEventShot = 1u, kEventBullet = 2u, kEventEnd = 4u; // s.hit for the others
        constexpr uint32_t kSpeedAt = 8u, kMagicAt = 10u;  // WEAPON_HAVE: speed, magic

        constexpr uint32_t kElementAttr = 0x001B69F0u;   // GetWeaponElementAttr(element)
        constexpr uint32_t kCheckCollision = 0x001AB740u; // checkCollision(radius, out, pos, move, 2: walls, monsters)
        constexpr uint32_t kHitSpark = 0x001AE980u, kSparks = 0x01EFC000u; // CHIT_MACHINGUN_EFFECT::Set(pos), the game's
        uint32_t g_shotScratch() { return g_scratch + 0x1A0u; } // a shot's place, its move, a hit's place, a target, zero
        static_assert(0x1A0u + 0x50u <= kClothAt - kScratchAt);

        // The sphere just set (CCollisionData's last, +0x3D80) given their weapon (as basic_damage gives the player's):
        // what monsters it hurts more, its status, its element, and two kinds.
        void weaponFields(uint8_t *ram, const R5900Context *ctx, Runtime *rt, uint32_t col, uint32_t have, uint32_t kind,
                          uint32_t kind2)
        {
            const uint32_t e = col + rd32(ram, col + 0x3D80u) * 0xA0u;
            uint32_t attr = 0u;
            call(rt, ram, ctx, kElementAttr, {rd8(ram, have + 0x16u)}, {}, &attr);
            wr32(ram, e + 100u, have + 0x1Cu);
            wr32(ram, e + 0x6Cu, static_cast<uint32_t>(static_cast<int32_t>(rd16s(ram, have + 0xEEu))));
            wr32(ram, e + 0x50u, attr), wr32(ram, e + 0x58u, kind), wr32(ram, e + 0x60u, kind2);
        }

        // Their shots in flight: Xiao's pebbles as step__5CSHOT moves the player's (a hit, a wall: a sphere where it is),
        // Osmond's bullets as CSHOT_MACHINGUN::Step (a wall: the game's spark; a monster: a sphere), their weapon's.
        void stepShots(uint8_t *ram, const R5900Context *ctx, Runtime *rt, const State &s)
        {
            const uint32_t status = rd32(ram, kDungeonInfo), col = rd32(ram, kNowColData);
            const uint32_t pos = g_shotScratch(), move = pos + 0x10u, out = pos + 0x20u;
            for (uint32_t i = 0; i < kShotCount; ++i)
            {
                Shot shot;
                get(ram, g_shots + i * sizeof shot, &shot, sizeof shot);
                if (!shot.kind)
                    continue;
                const uint32_t have = status ? weaponHave(ram, status, shot.kind == kPebble ? 1u : 5u) : 0u;
                wrf(ram, pos, shot.x), wrf(ram, pos + 4u, shot.y), wrf(ram, pos + 8u, shot.z), wrf(ram, pos + 12u, 1.0f);
                wrf(ram, move, shot.vx), wrf(ram, move + 4u, shot.vy), wrf(ram, move + 8u, shot.vz), wrf(ram, move + 12u, 1.0f);
                uint32_t hit = 0u, index = 0xFFFFFFFFu;
                if (shot.kind == kPebble)
                {
                    call(rt, ram, ctx, kCheckCollision, {out, pos, move, 2u}, {2.0f}, &hit);
                    if (!hit)
                        shot.x += shot.vx, shot.y += shot.vy, shot.z += shot.vz;
                    else
                    {
                        if (col && have)
                            call(rt, ram, ctx, kCollisionSet, {col, pos, static_cast<uint32_t>(shot.damage), 1u, 2u, 2u, 0u, 0u},
                                 {3.0f, 0.0f}, &index);
                        if (index < 0x60u)
                            weaponFields(ram, ctx, rt, col, have, 1u, 0u);
                        shot.kind = 0u;
                    }
                    if (--shot.life < 1)
                        shot.kind = 0u;
                }
                else if (++shot.life < 0xF0)
                {
                    call(rt, ram, ctx, kCheckCollision, {pos, pos, move, 2u}, {2.0f}, &hit);
                    shot.x = rdf(ram, pos), shot.y = rdf(ram, pos + 4u), shot.z = rdf(ram, pos + 8u);
                    if (hit == 1u)
                        call(rt, ram, ctx, kHitSpark, {kSparks, pos}, {}), shot.kind = 0u;
                    else if (hit == 3u)
                    {
                        if (col && have)
                            call(rt, ram, ctx, kCollisionSet, {col, pos, static_cast<uint32_t>(shot.damage), 2u, 2u, 2u, 0u, 0u},
                                 {4.0f, 1.0f}, &index);
                        if (index < 0x60u)
                            weaponFields(ram, ctx, rt, col, have, 5u, 6u);
                        shot.kind = 0u;
                    }
                    shot.x += shot.vx, shot.y += shot.vy, shot.z += shot.vz;
                }
                else
                    shot.kind = 0u;
                put(ram, g_shots + i * sizeof shot, &shot, sizeof shot);
            }
        }
        void addShot(uint8_t *ram, uint16_t kind, const float (&at)[3], const float (&move)[3], int32_t life, int32_t damage)
        {
            for (uint32_t i = 0; i < kShotCount; ++i)
            {
                Shot shot;
                get(ram, g_shots + i * sizeof shot, &shot, sizeof shot);
                if (shot.kind)
                    continue;
                shot = {at[0], at[1], at[2], move[0], move[1], move[2], life, kind,
                        static_cast<int16_t>(std::clamp<int32_t>(damage, 0, 0x7FFF))};
                put(ram, g_shots + i * sizeof shot, &shot, sizeof shot);
                return;
            }
        }

        // The gauge refills as motionDrive refills the player's: the weapon's speed / 30 a frame (at least 1), halved in
        // goo, doubled strong, then Toan's and Ungaga's a quarter (none while attacking), Xiao's and Ruby's 1.5 times,
        // Osmond's half once it ran out (none before: he fires it down).
        void fillGauge(const uint8_t *ram, State &s, uint32_t character, uint32_t have)
        {
            if (!have || static_cast<int32_t>(s.gauge) >= 100)
                return;
            float rate = static_cast<float>(rd16s(ram, have + kSpeedAt)) / 30.0f;
            if (s.ailments & kGoo)
                rate /= 2.0f;
            if (s.ailments & kStrong)
                rate *= 2.0f;
            rate = std::max(rate, 1.0f);
            if (character == 0u || character == 4u)
                rate = s.swing ? 0.0f : rate * 0.25f;
            else if (character == 1u || character == 3u)
                rate *= 1.5f;
            else if (character == 5u)
                rate = s.over ? rate * 0.5f : 0.0f;
            s.gauge += rate;
            if (static_cast<int32_t>(s.gauge) > 99)
                s.gauge = 100.0f, s.over = 0u;
        }

        void attackStep(uint8_t *ram, const R5900Context *ctx, Runtime *rt, State &s, uint32_t character, bool pressed,
                        bool held, bool &turn)
        {
            const auto sound = [&](uint32_t id) { call(rt, ram, ctx, kSoundPlay, {id, 0xFFFFFFFFu, 0u}, {}); };
            const float t = s.t;
            const uint32_t info = rd32(ram, posed(ram, s) + 0x2E0u + 0x64u);
            const auto ending = [&](uint32_t m, float within) {
                const float end = info ? static_cast<float>(static_cast<int32_t>(rd32(ram, info + m * 0x10u + 4u))) : 0.0f;
                return end - within <= t && t <= end;
            };
            const auto begin = [&](uint32_t m) { s.swing = 1u, s.act = m, s.released = 0u, s.queued = 0u, s.lunge = 0.0f, turn = true; };
            const auto finish = [&] { s.swing = 0u, s.act = 0u, s.lunge = 0.0f, s.queued = 0u; };
            if (!s.swing)
            {
                if (!pressed)
                    return;
                if (character == 1u && static_cast<int32_t>(s.gauge) == 100)
                    begin(kAim), s.gauge = 0.0f, sound(0x190u);
                else if (character == 2u && s.gauge >= 100.0f)
                    begin(kFirstSwing), s.gauge = 0.0f;
                else if (character == 3u && static_cast<int32_t>(s.gauge) == 100)
                    begin(kAim), s.gauge = 0.0f, s.charge = 0;
                else if (character == 4u && s.cool < 1)
                    begin(0x25u);
                else if (character == 5u && !s.over)
                    begin(kAim), sound(0x1A4u);
                return;
            }
            if (!held)
                s.released = 1u;
            switch (character)
            {
            case 1u: // Xiao: aim, held (turning), loosed at the release (s.charge: the pebble flew)
                if (s.act == kAim && ending(kAim, 2.0f))
                    s.act = s.released ? kLoose : kHold, s.charge = 0;
                else if (s.act == kHold && s.released)
                    s.act = kLoose, s.charge = 0;
                else if (s.act == kLoose && ending(kLoose, 2.0f))
                    finish();
                break;
            case 2u: // Goro: the blow (held at its height: a charge), the charged smash
                if (s.act == kFirstSwing)
                {
                    if (94.5f <= t && t <= 95.0f)
                        s.lunge = 0.25f;
                    if (95.0f <= t && t <= 95.5f && !s.released)
                        s.act = kGoroCharge, s.charge = 0, s.lunge = 0.0f;
                    else if (ending(kFirstSwing, 1.0f))
                        finish();
                }
                else if (s.act == kGoroCharge)
                {
                    s.charge = std::min<int32_t>(s.charge + 1, kCharged + 1);
                    if (!held)
                    {
                        if (s.charge < static_cast<int32_t>(kCharged))
                            begin(kFirstSwing), s.gauge -= 15.0f;
                        else
                            s.act = kGoroSmash, s.gauge = 0.0f, sound(0x108u), wearShot(ram, ctx, rt, 2u, 2.0f);
                    }
                }
                else if (s.act == kGoroSmash && ending(kGoroSmash, 1.0f))
                    finish();
                break;
            case 3u: // Ruby: a shot, or held: charging (turning), a stronger one at the release
                if (s.act == kAim)
                {
                    if (126.0f <= t && t < 126.3f && !s.released)
                        s.act = kRubyCharge, s.charge = 0;
                    else if (ending(kAim, 1.0f))
                        finish();
                }
                else if (s.act == kRubyCharge)
                {
                    call(rt, ram, ctx, kSeqSound, {0x193u, 5u, 0u}, {});
                    s.charge = std::min<int32_t>(s.charge + 1, kRubyFull);
                    if (s.released)
                        s.act = kRubyRelease, s.gauge = 0.0f;
                }
                else if (s.act == kRubyRelease && ending(kRubyRelease, 1.0f))
                    finish();
                break;
            case 4u: // Ungaga: three blows while the button comes again (and the gauge allows), or held: shots
                if (pressed && (s.act == 0x25u || s.act == 0x26u) && s.gauge >= 40.0f)
                    s.queued = 1u;
                if (s.act == 0x25u && ending(0x25u, 1.0f))
                {
                    if (s.queued)
                        s.gauge = std::max(s.gauge - 20.0f, 0.0f), s.act = 0x26u, s.queued = 0u, s.released = 0u, turn = true;
                    else if (!s.released)
                        s.act = kUngagaCharge;
                    else
                        finish(), s.cool = 20;
                }
                else if (s.act == 0x26u)
                {
                    if (679.0f <= t && t <= 679.5f)
                        s.lunge = 0.25f;
                    if (ending(0x26u, 0.5f))
                    {
                        if (s.queued)
                            s.gauge = std::max(s.gauge - 20.0f, 0.0f), s.act = 0x27u, s.queued = 0u;
                        else
                            finish();
                    }
                }
                else if (s.act == 0x27u)
                {
                    if (699.0f <= t && t <= 699.5f)
                        s.lunge = 0.0f;
                    if (ending(0x27u, 1.0f))
                        finish();
                }
                else if (s.act == kUngagaCharge)
                {
                    if (s.released)
                        finish();
                    else if (ending(kUngagaCharge, 2.0f))
                        s.act = kUngagaShoot, s.charge = 0, sound(0x1A6u);
                }
                else if (s.act == kUngagaShoot)
                {
                    if (++s.charge > 0x1D)
                        s.charge = 0, s.hit |= kEventShot;
                    if (s.released)
                        s.act = kUngagaRest;
                }
                else if (s.act == kUngagaRest && ending(kUngagaRest, 2.0f))
                    finish(), s.hit |= kEventEnd;
                break;
            case 5u: // Osmond: fires while held (turning), the gauge running down
            {
                call(rt, ram, ctx, kSeqSound, {0x190u, 5u, 0u}, {});
                const uint32_t status = rd32(ram, kDungeonInfo);
                const float speed = status ? static_cast<float>(rd16s(ram, weaponHave(ram, status, 5u) + kSpeedAt)) : 0.0f;
                s.gauge -= 1.5f - 0.01f * speed;
                if (s.gauge <= 0.0f)
                {
                    finish(), s.over = 1u;
                    break;
                }
                if (++s.flash > 9)
                    s.flash = 0, s.hit |= kEventShot;
                if (++s.burst > 9)
                    s.burst = 0, s.hit |= kEventBullet;
                if (s.released)
                    finish(), s.hit |= kEventEnd;
                break;
            }
            default:
                finish();
            }
        }

        // Knocked out: down until revived, or a Revival Powder brings them back at once with half their life.
        void knockOut(uint8_t *ram, const R5900Context *ctx, Runtime *rt, State &s, uint32_t status, int32_t lifeMax)
        {
            s.hurt = 0u, s.ailments = 0u, s.ailTime = 0, s.revive = 0u;
            const bool powder = status && revival(ram, ctx, rt, status);
            if (powder)
                s.life = std::max(1, lifeMax / 2), s.spared = kSpared;
            else
                s.spared = 0u, s.down = kDownFrames;
            if (probe())
                std::fprintf(stderr, "[dc:coop] %u: player %u knocked out%s\n", frameOf(rt), g_player + 1u, powder ? ": a Revival Powder" : "");
        }

        void step(uint8_t *ram, const R5900Context *ctx, Runtime *rt, State &s)
        {
            const float px = rdf(ram, kCharaMain + 0x10u), py = rdf(ram, kCharaMain + 0x14u), pz = rdf(ram, kCharaMain + 0x18u);
            const float fx = s.x - px, fz = s.z - pz;
            if (s.magic != kMagic || !s.active || !std::isfinite(s.x) || fx * fx + fz * fz > kLeash * kLeash)
            {
                const State old = s;
                float at[3] = {px, py, pz};
                collide(ram, ctx, rt, at, {kSpawnAt[g_player][0], 0.0f, kSpawnAt[g_player][1]});
                s = State{};
                s.magic = kMagic, s.active = 1u, s.x = at[0], s.y = at[1], s.z = at[2], s.yaw = rdf(ram, kCharaMain + 0x64u);
                s.motion = kStanding;
                if (old.magic == kMagic)
                {
                    s.life = old.life, s.lifeSet = old.lifeSet, s.down = old.down, s.rising = old.rising;
                    s.ailments = old.ailments, s.ailTime = old.ailTime, s.poisonCount = old.poisonCount, s.seed = old.seed;
                    s.chara = old.chara, s.block = old.block, s.poolBase = old.poolBase;
                    std::memcpy(s.records, old.records, sizeof s.records);
                    s.blockChara = old.blockChara, s.blockWeapon = old.blockWeapon, s.failed = old.failed;
                    std::memcpy(s.lives, old.lives, sizeof s.lives), s.livesSet = old.livesSet;
                    s.gauge = old.gauge, s.over = old.over, s.cool = old.cool, s.glow = old.glow; // a glow: put out
                }
                get(ram, kCharaMain + kMotionState, s.motionState, kMotionStateSize);
                get(ram, kCharaMain + kMotionFields, s.motionFields, kMotionFieldsSize);
                return;
            }
            auto &libraries = rt->port->libraries();
            bozo::libs::PadInputState pad = libraries.pad.peek(static_cast<int>(g_player), static_cast<uint32_t>(libraries.framesEnded));
            float ax = 0.0f, ay = 0.0f; // right, up
            if (pad.buttons & (1u << 4)) ay += 1.0f;
            if (pad.buttons & (1u << 6)) ay -= 1.0f;
            if (pad.buttons & (1u << 5)) ax += 1.0f;
            if (pad.buttons & (1u << 7)) ax -= 1.0f;
            const float sx = (pad.lx - 128.0f) / 127.0f, sy = (128.0f - pad.ly) / 127.0f;
            if (sx * sx + sy * sy > 0.09f)
                ax = sx, ay = sy;
            float amount = std::sqrt(ax * ax + ay * ay);
            // The attack button: the game's masks are the pad's bytes swapped (0x40: Cross, 0x800: Start).
            const uint32_t okMask = rd32(ram, kPadInputOk) & 0xFFFFu;
            const uint32_t attack = ((okMask & 0xFFu) << 8) | (okMask >> 8);
            // Their own dungeon controls (dc_actions.h): each action they hold stands as the button read for it below.
            if (const uint32_t actions = dc::actions::held(pad))
            {
                pad.buttons = static_cast<uint16_t>(pad.buttons & ~(attack | kSquare | kSelect));
                if (actions & dc::actions::bit(dc::actions::Attack))
                    pad.buttons = static_cast<uint16_t>(pad.buttons | attack);
                if (actions & dc::actions::bit(dc::actions::UseItem))
                    pad.buttons = static_cast<uint16_t>(pad.buttons | kSquare);
                if (actions & dc::actions::bit(dc::actions::ChangeCharacter))
                    pad.buttons = static_cast<uint16_t>(pad.buttons | kSelect);
            }
            bool pressed = (pad.buttons & attack) && !(s.buttons & attack);
            const bool item = (pad.buttons & kSquare) && !(s.buttons & kSquare);
            const uint32_t previous = s.buttons;
            s.buttons = pad.buttons;
            s.hit = 0u;
            if (s.spared)
                --s.spared;
            const uint32_t status = rd32(ram, kDungeonInfo);
            const int8_t who = status ? static_cast<int8_t>(rd8(ram, status + 4u)) : 0;
            (void)who;
            // Select: the next character of the party (as the battle menu's change lists them), when nothing holds them.
            // A Limited Zone for one character (0-5) holds them to it as it holds player 1 (the battle menu's change shut):
            // Select does nothing, and they become that character as soon as nothing holds them.
            const bool idle = status && !s.swing && !s.hurt && !s.down && !s.rising && !(s.ailments & kFrozen);
            const int8_t party = status ? static_cast<int8_t>(rd8(ram, status + 5u)) : 1;
            const int32_t zone = status ? static_cast<int32_t>(rd32(ram, status + kZone)) : -1;
            const bool locked = zone >= 0 && zone < std::min<int32_t>(party, 6);
            const auto become = [&](uint32_t c) {
                // Each has their own life, as the party's have theirs (a character not played yet: full).
                if (s.chara < 6u && s.lifeSet)
                    s.lives[s.chara] = s.life, s.livesSet |= 1u << s.chara;
                s.chara = c;
                if (s.livesSet & (1u << s.chara))
                    s.life = s.lives[s.chara];
                else
                    s.lifeSet = 0u;
            };
            if (idle && locked && s.chara != static_cast<uint32_t>(zone))
                become(static_cast<uint32_t>(zone));
            else if (idle && !locked && (pad.buttons & kSelect) && !(previous & kSelect))
                become(party > 1 ? (s.chara + 1u) % static_cast<uint32_t>(std::min<int8_t>(party, 6)) : 0u);
            const uint32_t character = s.chara < 6u ? s.chara : 0u;
            const int32_t lifeMax = status ? std::max<int32_t>(1, rd16s(ram, status + character * 2u + 6u)) : 1;
            if (!s.lifeSet)
                s.life = lifeMax, s.lifeSet = 1u;
            s.life = std::min(s.life, lifeMax);
            uint32_t still = 0u; // a motion that holds them: knocked down, lying, getting up
            if (s.down)
            {
                // The fall, then lying until a standing player has been beside them long enough.
                still = kDownFrames - s.down < kFallFrames ? kFall : kLying;
                if (kDownFrames - s.down < kFallFrames)
                    --s.down;
                else if (standingBeside(ram, g_player, s.x, s.z))
                {
                    if (++s.revive >= kReviveFrames)
                    {
                        s.down = 0u, s.revive = 0u, s.rising = kGetUpFrames;
                        if (probe())
                            std::fprintf(stderr, "[dc:coop] %u: player %u revived\n", frameOf(rt), g_player + 1u);
                    }
                }
                else
                    s.revive = 0u;
            }
            else if (s.rising)
            {
                still = kGetUp;
                if (!--s.rising)
                    s.life = std::max(1, lifeMax / 2), s.spared = kSpared;
            }
            if (s.hurt)
                --s.hurt;
            if (s.ailments & kFrozen)
                amount = 0.0f, pressed = false, s.queued = 0u; // frozen: no step, no blow (a swing playing ends)
            if (still || s.hurt)
            {
                // Hit: no control until the motion is over, the knock-back slowing.
                amount = 0.0f, pressed = false;
                s.swing = 0u, s.queued = 0u, s.lunge = 0.0f, s.act = 0u;
            }
            if ((s.ailments & kFrozen) && character != 0u)
                s.swing = 0u, s.act = 0u, s.lunge = 0.0f; // their held attacks end (Toan's swing plays out)
            // Their attacks need their own model (or player 1's, the same character): its motions.
            if (static_cast<int32_t>(character) != who && !(bodyOf(ram, s) && s.blockChara == s.chara))
                pressed = false, s.swing = 0u, s.act = 0u, s.lunge = 0.0f;
            std::memcpy(&s.t, s.motionState, 4);
            fillGauge(ram, s, character, status ? weaponHave(ram, status, character) : 0u);
            if (s.cool > 0)
                --s.cool;
            bool turn = false; // a swing starts: it faces the stick, as Toan's do
            // Aiming (Xiao's held shot, Ruby's charge, Osmond firing): they turn with the stick, without a step.
            bool aim = false;
            if (character != 0u)
            {
                attackStep(ram, ctx, rt, s, character, pressed, (pad.buttons & attack) != 0u, turn);
                aim = s.swing && ((character == 1u && (s.act == kAim || s.act == kHold)) ||
                                  (character == 3u && (s.act == kAim || s.act == kRubyCharge)) || character == 5u);
            }
            else if (s.swing)
            {
                // Toan's combo: the swing's end (its motion's last frame) goes on to the next if the button came again.
                float t;
                std::memcpy(&t, s.motionState, 4);
                const uint32_t info = rd32(ram, posed(ram, s) + 0x2E0u + 0x64u);
                const float end = info ? static_cast<float>(static_cast<int32_t>(rd32(ram, info + s.motion * 0x10u + 4u))) : 0.0f;
                const Swing &w = kSwing[s.swing - 1u];
                if (w.from <= t && t <= w.to)
                    s.hit = s.swing;
                if (pressed)
                    s.queued = 1u;
                if (s.swing == kSwings && t >= kLungeEnd)
                    s.lunge = 0.0f;
                if (end - 1.0f <= t && t <= end)
                {
                    if (s.queued && s.swing < kSwings)
                        ++s.swing, turn = true;
                    else
                        s.swing = 0u, s.lunge = 0.0f;
                    s.queued = 0u;
                }
            }
            else if (pressed && character == 0u)
                s.swing = 1u, s.queued = 0u, s.lunge = kLunge, turn = true;
            // The camera's forward on the floor.
            const float cx = rdf(ram, kCamera + 0x270u) - rdf(ram, kCamera + 0x260u);
            const float cz = rdf(ram, kCamera + 0x278u) - rdf(ram, kCamera + 0x268u);
            const float cl = std::sqrt(cx * cx + cz * cz);
            if (!(cl > 0.001f))
                amount = 0.0f;
            float dx = 0.0f, dz = 0.0f;
            if (amount >= 0.01f)
            {
                const float fwx = cx / cl, fwz = cz / cl; // forward
                const float rgx = -fwz, rgz = fwx;        // right
                dx = fwx * ay + rgx * ax, dz = fwz * ay + rgz * ax;
                const float scale = kSpeed * std::fmin(amount, 1.0f) / amount * (s.ailments & kGoo ? 0.5f : 1.0f);
                dx *= scale, dz *= scale;
                if (!s.swing || turn || aim)
                    s.yaw = std::atan2(dx, dz);
            }
            if (s.swing)
                // Swinging: no running, the combo's lunge along their facing.
                dx = s.lunge * std::sin(s.yaw), dz = s.lunge * std::cos(s.yaw), amount = 0.0f;
            if (s.hurt || still)
                dx = s.kx, dz = s.kz, s.kx *= kKnockDecay, s.kz *= kKnockDecay;
            const uint32_t attackMotion = character == 0u ? kFirstSwing + s.swing - 1u : s.act;
            s.motion = still ? still : s.hurt ? kHurt : s.swing ? attackMotion : amount < 0.01f ? kStanding : kRunning;
            // As MoveChara moves Toan: the walls stop it, it falls at the game's gravity (at most 10 a frame) and
            // lands on floors.
            // Monsters stop them as they stop Toan (MoveCheck: no step into a monster's body).
            if (const uint32_t unit = rd32(ram, kMonsterUnit); unit && (dx != 0.0f || dz != 0.0f))
            {
                const uint32_t pos = g_scratch + 0x160u, move = g_scratch + 0x170u;
                wrf(ram, pos, s.x), wrf(ram, pos + 4u, s.y), wrf(ram, pos + 8u, s.z), wrf(ram, pos + 12u, 1.0f);
                wrf(ram, move, dx), wrf(ram, move + 4u, s.vy), wrf(ram, move + 8u, dz), wrf(ram, move + 12u, 1.0f);
                if (call(rt, ram, ctx, kMonsterMoveCheck, {unit, pos, move, 0u}, {}))
                    dx = rdf(ram, move), dz = rdf(ram, move + 8u);
            }
            float at[3] = {s.x, s.y, s.z};
            const bool ground = collide(ram, ctx, rt, at, {dx, s.vy, dz});
            s.x = at[0], s.y = at[1], s.z = at[2];
            s.vy = ground ? 0.0f : std::fmax(s.vy - rdf(ram, kGravity), -10.0f);
            // The monsters' hits, as BtCheckDamageProc tests Toan's place.
            const uint32_t col = rd32(ram, kNowColData);
            if (!s.spared && !s.down && !s.rising && col && status)
            {
                const uint32_t at4 = g_scratch + 0x120u;
                wrf(ram, at4, s.x), wrf(ram, at4 + 4u, s.y), wrf(ram, at4 + 8u, s.z), wrf(ram, at4 + 12u, 1.0f);
                const float height = rdf(ram, kHitHeights + std::min(character, 4u) * 4u);
                uint32_t hit = 0xFFFFFFFFu;
                call(rt, ram, ctx, kCheckHitUser, {col, at4, 1u}, {height}, &hit);
                if (hit < 0x60u)
                {
                    const uint32_t sphere = col + hit * 0xA0u;
                    if (rd32(ram, sphere + 0x48u) != 3u)
                        fill(ram, col + hit * 4u + 0x3C00u, 0, 4);
                    float kx = s.x - rdf(ram, sphere), kz = s.z - rdf(ram, sphere + 8u);
                    const float kl = std::sqrt(kx * kx + kz * kz);
                    if (kl > 0.001f)
                        kx /= kl, kz /= kl;
                    else
                        kx = -std::sin(s.yaw), kz = -std::cos(s.yaw);
                    s.kx = kx * kKnock, s.kz = kz * kKnock;
                    if (kl > 0.001f)
                        s.yaw = std::atan2(-kx, -kz); // facing the blow
                    s.hurt = kHurtFrames, s.spared = kSpared;
                    s.swing = 0u, s.queued = 0u, s.lunge = 0.0f, s.act = 0u;
                    // The damage: the attack less the defence (half their life for the 0x80000 attacks).
                    const int32_t defence = static_cast<int32_t>(rd32(ram, status + character * 4u + 0x4348u));
                    int32_t damage = static_cast<int32_t>(rd32(ram, sphere + 0x34u)) - (s.ailments & kStrong ? defence * 2 : defence);
                    blowStatuses(ram, ctx, rt, s, status, rd32(ram, sphere + 0x50u));
                    damage = std::max(damage, 0);
                    if (rd32(ram, sphere + 0x50u) & 0x80000u)
                        damage = lifeMax >> 1;
                    s.life = std::max(s.life - damage, 0);
                    const uint32_t values = rd32(ram, kHitValues), mark = g_scratch + 0x130u;
                    if (values)
                    {
                        wrf(ram, mark, s.x), wrf(ram, mark + 4u, s.y + height), wrf(ram, mark + 8u, s.z), wrf(ram, mark + 12u, 1.0f);
                        call(rt, ram, ctx, kHitValueEntry, {values, mark, static_cast<uint32_t>(damage), 2u, 0u}, {});
                    }
                    if (s.life == 0)
                        knockOut(ram, ctx, rt, s, status, lifeMax);
                }
            }
            // Statuses run their time (motionDrive's and BtStatusErrStep's).
            if ((s.ailments & (kFrozen | kStrong)) && s.ailTime > 0 && !--s.ailTime)
                s.ailments = 0u;
            if (++s.poisonCount > 179u)
            {
                s.poisonCount = 0u;
                if ((s.ailments & kPoison) && !s.down && !s.rising && s.life > 0)
                {
                    const int32_t loss = static_cast<int32_t>(0.04 * static_cast<double>(lifeMax));
                    s.life = std::max(s.life - loss, 0);
                    const uint32_t values = rd32(ram, kHitValues), mark = g_scratch + 0x130u;
                    if (values)
                    {
                        const float height = rdf(ram, kHitHeights + std::min(character, 4u) * 4u);
                        wrf(ram, mark, s.x), wrf(ram, mark + 4u, s.y + height), wrf(ram, mark + 8u, s.z), wrf(ram, mark + 12u, 1.0f);
                        call(rt, ram, ctx, kHitValueEntry, {values, mark, static_cast<uint32_t>(loss), 2u, 0u}, {});
                    }
                    if (s.life == 0)
                        knockOut(ram, ctx, rt, s, status, lifeMax);
                }
            }
            if (status)
                heal(ram, ctx, rt, s, status, lifeMax, item);
            keepOut(ram, s);
            stepShots(ram, ctx, rt, s);
        }

        // Whether player p (1-3) takes part: online, a player of the session (its pad slot); here, player 2 always
        // (DC_COOP=1), players 3 and 4 with a pad (a gamepad or a script).
        bool present(Runtime *rt, uint32_t p)
        {
            if (bozo::net::live())
                return ((bozo::net::playerMask() >> p) & 1u) != 0u;
            if (p == 1u)
                return true;
            auto &libraries = rt->port->libraries();
            return libraries.pad.peek(static_cast<int>(p), static_cast<uint32_t>(libraries.framesEnded)).connected;
        }

        // The player the monster the unit is stepping goes for (0: player 1): the nearest one in the fight, kept until
        // another is clearly nearer.
        uint32_t whom(const uint8_t *ram, Shared &h)
        {
            const uint32_t unit = rd32(ram, kMonsterUnit) & bozo::kRamMask;
            if (!unit)
                return 0u;
            const uint32_t i = rd32(ram, unit + 0x90u);
            if (i >= kMonsters)
                return 0u;
            const uint32_t at = unit + 0x1FCE0u + i * 0x3510u;
            const float mx = rdf(ram, at), mz = rdf(ram, at + 8u);
            float distance[kPlayers];
            bool in[kPlayers] = {!h.oneDown};
            const float tx = rdf(ram, kCharaMain + 0x10u) - mx, tz = rdf(ram, kCharaMain + 0x18u) - mz;
            distance[0] = std::sqrt(tx * tx + tz * tz);
            for (uint32_t p = 1; p < kPlayers; ++p)
            {
                const State s = stateOf(ram, p);
                in[p] = joined(s) && !s.down && !s.rising; // knocked out: out of the fight
                const float sx = s.x - mx, sz = s.z - mz;
                distance[p] = in[p] ? std::sqrt(sx * sx + sz * sz) : 0.0f;
            }
            uint32_t best = 0u;
            for (uint32_t p = 1; p < kPlayers; ++p)
                if (in[p] && (!in[best] || distance[p] < distance[best]))
                    best = p;
            uint32_t now = h.whom[i] < kPlayers && in[h.whom[i]] ? h.whom[i] : best;
            if (distance[best] + kSwitch < distance[now])
                now = best;
            h.whom[i] = static_cast<uint8_t>(now);
            return now;
        }

        // A monster script's built-in that reads the player's place: another player's for the monsters after them.
        template <uint32_t N>
        void builtinHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            if (enabled() && rt->functions.generated(kDunResident) && freePlay(ram))
            {
                Shared h = loadShared(ram);
                const uint32_t p = whom(ram, h);
                storeShared(ram, h);
                if (p)
                {
                    const State s = stateOf(ram, p);
                    uint8_t toan[12];
                    get(ram, kCharaMain + 0x10u, toan, sizeof toan);
                    wrf(ram, kCharaMain + 0x10u, s.x), wrf(ram, kCharaMain + 0x14u, s.y), wrf(ram, kCharaMain + 0x18u, s.z);
                    R5900Context c = *ctx;
                    c.r[31].ud[0] = kReturnSentinel;
                    c.pc = kBuiltins[N];
                    c.leaving = false;
                    g_builtin[N](ram, &c, rt);
                    put(ram, kCharaMain + 0x10u, toan, sizeof toan);
                    ctx->r[2] = c.r[2], ctx->r[3] = c.r[3], ctx->f[0] = c.f[0];
                    ctx->cycles = c.cycles, ctx->checkpoints = c.checkpoints;
                    ctx->pc = ctx->r[31].uw[0];
                    return;
                }
            }
            g_builtin[N](ram, ctx, rt);
        }

        void second(uint8_t *ram, R5900Context *ctx, Runtime *rt);

        // The game steps Toan (MoveChara...): the motion state it starts from, kept for second()'s re-pose.
        // Player 1 knocked out while another player stands (their Step, after MoveChara's task this frame): when the fall
        // is over (200 has gone on to 0xC9 or 0xCA) they are held lying instead, out of the fight, until a standing player
        // has been beside them for kReviveFrames: then they get up with half their life (as a Revival Powder gives it),
        // spared a while (MoveChara's 0xA0 after a powder). Once no other player stands, the game goes on as it would
        // have: the run's end, or another character.
        constexpr uint32_t kSpareFrames = 0x01DC44A4u;      // MoveChara: frames no hit lands on the player
        constexpr uint32_t kGameMotion = 0x01DC448Cu;       // MoveChara: the player's motion to play
        constexpr uint32_t kStatusShown = 0x01EA7690u;      // the HUD's status (0 while the player is down)
        constexpr uint32_t kDownFlags = 0x01DC44ECu;        // MoveChara: the player is down
        constexpr uint32_t kAmbient = 0x01DC1000u;          // DUN: setUnitAmbientAnime(r, g, b, a, time)
        void oneDown(uint8_t *ram, const R5900Context *ctx, Runtime *rt, Shared &h)
        {
            const uint32_t status = rd32(ram, kDungeonInfo), task = rd32(ram, kGameTask);
            if (!status)
                return;
            const int32_t chara = static_cast<int8_t>(rd8(ram, status + 4u));
            const uint32_t life = status + static_cast<uint32_t>(chara) * 2u + 0x12u, most = life - 0xCu;
            if (!h.oneDown && (task == 0xC9u || task == 0xCAu) && othersStand(ram))
            {
                h.oneDown = kHeldTask, h.oneRevive = 0u, h.oneThen = task;
                wr32(ram, kGameTask, kHeldTask);
                if (probe())
                    std::fprintf(stderr, "[dc:coop] %u: player 1 knocked out: held (the game's next: 0x%X)\n", frameOf(rt), task);
                return;
            }
            if (h.oneDown == kHeldTask && task == kHeldTask)
            {
                if (!othersStand(ram))
                {
                    h.oneDown = 0u;
                    wr32(ram, kGameTask, h.oneThen);
                    if (probe())
                        std::fprintf(stderr, "[dc:coop] %u: every player down: the game's 0x%X\n", frameOf(rt), h.oneThen);
                    return;
                }
                if (!standingBeside(ram, 0u, rdf(ram, kCharaMain + 0x10u), rdf(ram, kCharaMain + 0x18u)))
                    h.oneRevive = 0u;
                else if (++h.oneRevive >= kReviveFrames)
                {
                    wr16(ram, life, static_cast<int16_t>(std::max(1, rd16s(ram, most) >> 1)));
                    // Getting up: the motion from its start, played (the fall left it held on its last frame).
                    wrf(ram, kCharaMain + kMotionFields, 1.0f), wr32(ram, kCharaMain + kMotionFields + 4u, 0u);
                    wr32(ram, kCharaMain + 0xC68u, kGetUp), wr32(ram, kGameMotion, kGetUp);
                    h.oneDown = kRisingTask, h.oneRise = kGetUpFrames;
                    wr32(ram, kGameTask, kRisingTask);
                    if (probe())
                        std::fprintf(stderr, "[dc:coop] %u: player 1 revived\n", frameOf(rt));
                }
                return;
            }
            if (h.oneDown == kRisingTask && task == kRisingTask)
            {
                if (--h.oneRise)
                    return;
                // As MoveChara's return from a Revival Powder (0x213): status, HUD and play back.
                wr32(ram, status + kZone - 4u, 0u); // +0x8B0C: the status steps again
                wr32(ram, kStatusShown, 1u), wr32(ram, kDownFlags, 0u);
                wr32(ram, kGameMotion, kStanding), wr32(ram, kSpareFrames, 0xA0u);
                call(rt, ram, ctx, kAmbient, {}, {160.0f, 1.0f, 255.0f, 0.0f, 0.0f});
                h.oneDown = 0u;
                wr32(ram, kGameTask, 0u);
                return;
            }
            if (h.oneDown && task != h.oneDown)
                h.oneDown = 0u; // the game took them elsewhere (a floor left, a warp)
        }

        // The dungeon left (GameLoop's end, LostGateKey first): for town (DUN 0x1D567F8 0) the game gives every character
        // their whole life back and clears their statuses; the other players too, up again.
        constexpr uint32_t kNextFloor = 0x01D567F8u; // DUN: GameLoop ends for the next floor (else: for town)
        void lostGateKeyHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            if (enabled() && rt->functions.generated(kDunResident))
            {
                Shared h = loadShared(ram);
                h.oneDown = 0u;
                storeShared(ram, h);
                if (rd32(ram, kNextFloor) == 0u)
                    for (uint32_t p = 1; p < kPlayers; ++p)
                    {
                        State s = stateOf(ram, p);
                        if (s.magic != kMagic)
                            continue;
                        s.lifeSet = 0u, s.livesSet = 0u, s.down = 0u, s.rising = 0u, s.revive = 0u;
                        s.ailments = 0u, s.ailTime = 0, s.poisonCount = 0u, s.hurt = 0u;
                        put(ram, areaOf(p), &s, sizeof s);
                    }
            }
            g_lostGateKey(ram, ctx, rt);
        }

        void stepHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            if (ctx->r[4].uw[0] == kCharaMain && enabled())
            {
                Shared h = loadShared(ram);
                if (rt->functions.generated(kDunResident))
                    oneDown(ram, ctx, rt, h);
                h.toanValid = 1u;
                get(ram, kCharaMain + kMotionState, h.toanState, kMotionStateSize);
                get(ram, kCharaMain + kMotionFields, h.toanFields, kMotionFieldsSize);
                storeShared(ram, h);
            }
            g_step(ram, ctx, rt);
        }

        // The game draws Toan's shadow: the other players' first.
        void shadowHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            if (ctx->r[4].uw[0] == kCharaMain && enabled() && rt->functions.generated(kDunResident))
                for (uint32_t p = 1; p < kPlayers; ++p)
                {
                    use(p);
                    const State s = load(ram);
                    const uint32_t own = joined(s) ? posed(ram, s) : 0u;
                    if (own && own != kCharaMain)
                    {
                        // Their own body, as second() last posed it.
                        call(rt, ram, ctx, kShadowStep, {own}, {});
                        call(rt, ram, ctx, kDrawShadow, {own}, {});
                    }
                    else if (own)
                    {
                                    uint8_t toan[kSize];
                        get(ram, kCharaMain, toan, kSize);
                        put(ram, kCharaMain + kMotionState, s.motionState, kMotionStateSize);
                        put(ram, kCharaMain + kMotionFields, s.motionFields, kMotionFieldsSize);
                        put(ram, kCharaMain + 0xC68u, &s.motion, 4);
                        wrf(ram, kCharaMain + 0x10u, s.x), wrf(ram, kCharaMain + 0x14u, s.y), wrf(ram, kCharaMain + 0x18u, s.z);
                        wrf(ram, kCharaMain + 0x64u, s.yaw);
                        call(rt, ram, ctx, kShadowStep, {kCharaMain}, {});
                        call(rt, ram, ctx, kDrawShadow, {kCharaMain}, {});
                        // Toan's shadow posed again from his own state (ShadowStep copies the body's state afresh).
                        put(ram, kCharaMain, toan, kSize);
                        call(rt, ram, ctx, kShadowStep, {kCharaMain}, {});
                        put(ram, kCharaMain, toan, kSize);
                    }
                }
            g_shadow(ram, ctx, rt);
        }

        void drawHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            // Before Toan's own draw: the hook's context is an outcall's, so the original leaves for the runtime at its
            // first inner return and ends later; routines run on a copy of it (call) come back.
            if (ctx->r[4].uw[0] == kCharaMain && callerAt(ctx) == kDrawReturn && enabled() &&
                rt->functions.generated(kDunResident))
            {
                for (uint32_t p = 1; p < kPlayers; ++p)
                {
                    use(p);
                    second(ram, ctx, rt);
                }
                Shared h = loadShared(ram);
                h.toanValid = 0u;
                storeShared(ram, h);
            }
            g_draw(ram, ctx, rt);
        }

        // Toan's cloths (0: none).
        void cloths(const uint8_t *ram, uint32_t (&out)[kCloths])
        {
            const uint32_t list = rd32(ram, kCharaMain + kClothList);
            for (uint32_t i = 0; i < kCloths; ++i)
            {
                const uint32_t c = list ? rd32(ram, list + i * 4u) & bozo::kRamMask : 0u;
                out[i] = c && c + kClothEnd <= bozo::kRamSize ? c : 0u;
            }
        }

        // Their light: the scene's (Draw_MainUnit keeps it at its sp + 0x1D0 while Toan is drawn in his status's or his
        // blow's), or their status's colour (BtStatusErrColorSet's, its last one). Toan's light is kept at saved.
        void lightUp(uint8_t *ram, const R5900Context *ctx, Runtime *rt, const State &s, uint32_t saved)
        {
            const uint32_t light = g_scratch + 0x190u;
            call(rt, ram, ctx, kGetAmbient, {saved}, {});
            copy(ram, light, ctx->r[29].uw[0] + 0x1D0u, 16);
            struct Tint { uint32_t bit; float r, g, b; };
            static constexpr Tint kTints[] = {{kFrozen, 127.5f, 127.5f, 127.5f}, {kGoo, 50.0f, 75.0f, 127.5f},
                                              {kPoison, 47.0f, 0.5f, 63.75f}, {kStrong, 127.5f, 80.0f, 15.0f}};
            for (const Tint &t : kTints)
                if (s.ailments & t.bit)
                    wrf(ram, light, t.r), wrf(ram, light + 4u, t.g), wrf(ram, light + 8u, t.b);
            call(rt, ram, ctx, kSetAmbient, {light}, {});
        }

        // A swing's hit: a sphere at the weapon's tip, as it is now in their hand, their weapon's attack.
        void swingHit(uint8_t *ram, const R5900Context *ctx, Runtime *rt, const State &s, uint32_t weapon)
        {
            const uint32_t status = rd32(ram, kDungeonInfo), col = rd32(ram, kNowColData);
            if (!s.hit || !status || !col || !rd32(ram, weapon + 0xBCu))
                return;
            const uint32_t have = weaponHave(ram, status, s.chara < 6u ? s.chara : 0u);
            const Swing &w = kSwing[s.hit - 1u];
            const uint32_t tip = g_scratch + 0x100u, from = g_scratch + 0x110u;
            call(rt, ram, ctx, kGetFramePos, {rd32(ram, weapon + 0xBCu), kTipName, tip}, {});
            wrf(ram, tip + 12u, 1.0f);
            wrf(ram, from, s.x), wrf(ram, from + 4u, s.y), wrf(ram, from + 8u, s.z), wrf(ram, from + 12u, 1.0f);
            const int16_t attackValue = static_cast<int16_t>(rd16s(ram, have + 4u) * (s.ailments & kStrong ? 2 : 1));
            const uint32_t damage = static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(attackValue) * w.damage));
            uint32_t index = 0xFFFFFFFFu;
            call(rt, ram, ctx, kCollisionSet, {col, tip, damage, 1u, 2u, 2u, 0u, 0u}, {w.radius, 0.0f}, &index);
            if (index < 0x60u)
                weaponFields(ram, ctx, rt, col, have, 0u, 0u); // basic_damage(0, 0)'s, their weapon's
            call(rt, ram, ctx, kKickBack, {col, from, 2u}, {w.push, w.lift});
        }

        // The other characters' blows and shots, as their routines make them at these motion times: from their body's
        // and weapon's frames as they are now posed (as they are drawn), with their weapon's values, and their effect
        // (0: none loaded).
        constexpr uint32_t kEffectSet = 0x001ADD60u;     // CSHOT_EFFECT::Set(pos, target, kind, element, ., frame, .)
        constexpr uint32_t kEffectDmg = 0x001AE310u, kEffectAttribute = 0x001AE350u, kEffectWepStatus = 0x001AE380u;
        constexpr uint32_t kEffectVsMonster = 0x001AE3C0u, kEffectWait = 0x001AE1C0u, kEffectLoop = 0x001ADD20u;
        constexpr uint32_t kEffectRandom = 0x001AE250u, kEffectQuiet = 0x001AE210u;
        constexpr uint32_t kEffectOff = 0x001ACC10u, kEffectEnd = 0x001ACB30u; // OffEffect(slot; -1 all), EndEffect
        constexpr uint32_t kWorldPosition = 0x00128D60u; // CFrame::GetWorldPosition(out, offset)
        constexpr uint32_t kTipFrame = 0x0029FD80u, kWeaponFrame = 0x0029FD88u; // "dcol0", "weapon"
        constexpr uint32_t kSlingFrame = 0x01DC3398u, kItemFrame = 0x01DC3390u; // DUN: "eff30", "item"
        constexpr uint32_t kNoGlow = 0xFFu;
        constexpr uint32_t kEffectStep = 0x001AC180u, kEffectDraw = 0x001ABF20u; // CSHOT_EFFECT::Step, ::Draw
        constexpr uint32_t kNowMainEffect = 0x002A34ECu; // the player's CSHOT_EFFECT *
        void strike(uint8_t *ram, const R5900Context *ctx, Runtime *rt, State &s, uint32_t body, uint32_t weapon,
                    uint32_t effect, bool own)
        {
            const uint32_t character = s.chara < 6u ? s.chara : 0u;
            const uint32_t status = rd32(ram, kDungeonInfo), col = rd32(ram, kNowColData);
            if (character == 0u)
            {
                if (weapon)
                    swingHit(ram, ctx, rt, s, weapon);
                return;
            }
            if (!status)
                return;
            const bool fx = effect && rd32(ram, effect);
            // Ruby's glow, once her charge is over.
            if (s.glow && !(character == 3u && (s.act == kRubyCharge || s.act == kRubyRelease)))
            {
                if (fx && s.glow != kNoGlow)
                    call(rt, ram, ctx, kEffectOff, {effect, s.glow - 1u}, {});
                s.glow = 0u;
            }
            const uint32_t have = weaponHave(ram, status, character);
            const uint32_t root = rd32(ram, body + 0xBCu), weaponRoot = weapon ? rd32(ram, weapon + 0xBCu) : 0u;
            const int32_t attack = rd16s(ram, have + 4u) * (s.ailments & kStrong ? 2 : 1);
            const int32_t magic = ((rd16s(ram, have + 4u) >> 1) + (rd16s(ram, have + kMagicAt) >> 1)) * (s.ailments & kStrong ? 2 : 1);
            const float t = s.t;
            const uint32_t pos = g_shotScratch(), target = pos + 0x30u, zero = pos + 0x40u, from = pos + 0x10u;
            const float ahead[3] = {std::sin(s.yaw), 0.0f, std::cos(s.yaw)}; // getCharacterVector's, from their facing
            const auto sound = [&](uint32_t id) { call(rt, ram, ctx, kSoundPlay, {id, 0xFFFFFFFFu, 0u}, {}); };
            const auto within = [&](float a, float b) { return a <= t && t < b; };
            const auto frame = [&](uint32_t tree, uint32_t name) {
                uint32_t f = 0u;
                if (tree)
                    call(rt, ram, ctx, kSearchFrame, {tree, name}, {}, &f);
                return f;
            };
            // A frame's place (none: their middle).
            const auto place = [&](uint32_t tree, uint32_t name) {
                wrf(ram, zero, 0.0f), wrf(ram, zero + 4u, 0.0f), wrf(ram, zero + 8u, 0.0f), wrf(ram, zero + 12u, 1.0f);
                if (const uint32_t f = frame(tree, name))
                    call(rt, ram, ctx, kWorldPosition, {f, pos, zero}, {});
                else
                    wrf(ram, pos, s.x), wrf(ram, pos + 4u, s.y + 10.0f), wrf(ram, pos + 8u, s.z);
                wrf(ram, pos + 12u, 1.0f);
            };
            const auto aheadOf = [&] {
                for (uint32_t i = 0; i < 3u; ++i)
                    wrf(ram, target + i * 4u, rdf(ram, pos + i * 4u) + ahead[i]);
                wrf(ram, target + 12u, 1.0f);
            };
            const auto sphere = [&](uint32_t name, float radius, int32_t damage, uint32_t kind, uint32_t kind2, float push) {
                if (!col || !frame(weaponRoot, name))
                    return;
                place(weaponRoot, name);
                uint32_t index = 0xFFFFFFFFu;
                call(rt, ram, ctx, kCollisionSet, {col, pos, static_cast<uint32_t>(damage), 1u, 2u, 2u, 0u, 0u}, {radius, 0.0f}, &index);
                if (index >= 0x60u)
                    return;
                weaponFields(ram, ctx, rt, col, have, kind, kind2);
                if (push > 0.0f)
                {
                    wrf(ram, from, s.x), wrf(ram, from + 4u, s.y), wrf(ram, from + 8u, s.z), wrf(ram, from + 12u, 1.0f);
                    call(rt, ram, ctx, kKickBack, {col, from, 2u}, {push, rdf(ram, kGravity)});
                }
            };
            const auto fire = [&](uint32_t kind, uint32_t element, uint32_t on, uint32_t last) {
                uint32_t slot = 0xFFFFFFFFu;
                call(rt, ram, ctx, kEffectSet, {effect, pos, target, kind, element, 0u, on, last}, {}, &slot);
                return slot;
            };
            const auto arm = [&](int32_t damage, bool attr) {
                call(rt, ram, ctx, kEffectWepStatus, {effect, static_cast<uint32_t>(static_cast<int32_t>(rd16s(ram, have + 0xEEu)))}, {});
                call(rt, ram, ctx, kEffectVsMonster, {effect, have + 0x1Cu}, {});
                call(rt, ram, ctx, kEffectDmg, {effect, static_cast<uint32_t>(damage)}, {});
                if (attr)
                {
                    uint32_t a = 0u;
                    call(rt, ram, ctx, kElementAttr, {rd8(ram, have + 0x16u)}, {}, &a);
                    call(rt, ram, ctx, kEffectAttribute, {effect, a}, {});
                }
            };
            switch (character)
            {
            case 1u: // Xiao: the pebble, from the sling's eff30, 5 a frame along their facing
                if (s.act == kLoose && !s.charge && 251.0f < t && t < 255.0f)
                {
                    s.charge = 1;
                    sound(0x191u), sound(0x1A5u);
                    place(weaponRoot, kSlingFrame);
                    const float at[3] = {rdf(ram, pos), rdf(ram, pos + 4u), rdf(ram, pos + 8u)};
                    addShot(ram, kPebble, at, {ahead[0] * 5.0f, 0.0f, ahead[2] * 5.0f}, 0x78, attack);
                    wearShot(ram, ctx, rt, 1u, 1.0f);
                }
                break;
            case 2u: // Goro
                if (s.act == kFirstSwing)
                {
                    if (within(98.0f, 98.3f))
                        sound(0x1A4u);
                    if (99.0f <= t && t <= 102.0f)
                        sphere(kTipFrame, 5.0f, attack, 2u, 0u, 2.5f);
                }
                else if (s.act == kGoroSmash)
                {
                    if (462.0f <= t && t <= 482.0f)
                        sphere(kTipFrame, 5.0f, static_cast<int32_t>(static_cast<double>(attack) * 1.5), 2u, 1u, 0.0f);
                    if (within(482.0f, 482.4f) && fx)
                    {
                        // The wave along the floor (its target as GoroKey_Play's: up).
                        place(weaponRoot, kTipFrame);
                        wrf(ram, target, 0.001f), wrf(ram, target + 4u, 1.0f), wrf(ram, target + 8u, 0.001f), wrf(ram, target + 12u, 1.0f);
                        fire(2u, 0xFFFFFFFFu, 0u, 0xFFFFFFFFu);
                        arm(static_cast<int32_t>(1.2f * static_cast<float>(attack)), true);
                        call(rt, ram, ctx, kEffectWait, {effect, 0x2Du}, {});
                    }
                    if (within(471.0f, 471.4f))
                        sound(0x1A5u), sound(0x192u);
                    if (within(478.0f, 478.4f))
                        sound(0x192u);
                    if (within(481.0f, 481.4f))
                        sound(0x193u);
                }
                break;
            case 3u: // Ruby
            {
                const uint32_t element = rd8(ram, have + 0x16u);
                // A ball from her hand's weapon frame along her facing (BattleActionShotRuby); its twin wavers.
                const auto ball = [&](float times, bool twin) {
                    if (!fx)
                        return;
                    if (!twin)
                        place(root, kHandFrame), aheadOf();
                    if (fire(3u, element, 0u, 1u) == 0xFFFFFFFFu)
                        return;
                    call(rt, ram, ctx, kEffectWepStatus, {effect, static_cast<uint32_t>(static_cast<int32_t>(rd16s(ram, have + 0xEEu)))}, {});
                    call(rt, ram, ctx, kEffectVsMonster, {effect, have + 0x1Cu}, {});
                    call(rt, ram, ctx, kEffectDmg, {effect, static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(magic) * times))}, {});
                    if (twin)
                        call(rt, ram, ctx, kEffectRandom, {effect}, {2.0f}), call(rt, ram, ctx, kEffectQuiet, {effect}, {});
                };
                if (s.act == kRubyCharge && !s.glow)
                {
                    s.glow = kNoGlow;
                    if (fx)
                    {
                        place(root, kItemFrame);
                        wrf(ram, target, rdf(ram, pos)), wrf(ram, target + 4u, rdf(ram, pos + 4u)), wrf(ram, target + 8u, rdf(ram, pos + 8u));
                        wrf(ram, target + 12u, 1.0f);
                        const uint32_t slot = fire(3u, element, own ? frame(root, kItemFrame) : 0u, 0u);
                        call(rt, ram, ctx, kEffectLoop, {effect, 1u}, {});
                        if (slot < kNoGlow)
                            s.glow = slot + 1u;
                    }
                }
                if (s.act == kAim && within(128.0f, 128.3f))
                    ball(1.0f, false), sound(0x190u), sound(0x1A4u), wearShot(ram, ctx, rt, 3u, 0.8f);
                if (s.act == kRubyRelease)
                {
                    const bool full = s.charge >= static_cast<int32_t>(kRubyFull);
                    if (s.glow && within(full ? 216.0f : 216.5f, 217.5f))
                    {
                        if (fx && s.glow != kNoGlow)
                            call(rt, ram, ctx, kEffectOff, {effect, s.glow - 1u}, {});
                        s.glow = 0u;
                    }
                    if (full && within(216.0f, 216.4f))
                        ball(2.2f, false), ball(2.2f, true), sound(0x190u), sound(0x1A6u), wearShot(ram, ctx, rt, 3u, 1.8f);
                    else if (!full && within(216.5f, 216.9f))
                        ball(1.5f, false), sound(0x190u), sound(0x1A6u), wearShot(ram, ctx, rt, 3u, 1.2f);
                }
                break;
            }
            case 4u: // Ungaga: each blow two spheres (both ends of the spear), and the held shots
                if (s.act >= 0x25u && s.act <= 0x27u)
                {
                    const float push = 674.0f <= t && t <= 677.0f ? 1.2f : 686.0f <= t && t <= 692.0f ? 1.5f
                                     : 700.0f <= t && t <= 704.0f                                   ? 2.0f : 0.0f;
                    if (push > 0.0f)
                        sphere(kTipFrame, 6.0f, attack, 4u, 0u, push), sphere(kTipName, 6.0f, attack, 4u, 0u, push);
                    if (within(675.0f, 675.3f))
                        sound(0x1A4u);
                    if (within(687.0f, 687.3f) || within(700.0f, 700.3f))
                        sound(0x1A5u);
                }
                if (s.hit & kEventShot)
                    wearShot(ram, ctx, rt, 4u, 0.8f);
                if ((s.hit & kEventShot) && fx)
                {
                    call(rt, ram, ctx, kSeqSound, {0x192u, 0x1Eu, 1u}, {});
                    place(root, kWeaponFrame), aheadOf();
                    fire(4u, 2u, 0u, 0xFFFFFFFFu);
                    arm(static_cast<int32_t>(static_cast<float>(attack) * 1.5f), true);
                    call(rt, ram, ctx, kEffectWait, {effect, 0x2Du}, {});
                }
                if ((s.hit & kEventEnd) && fx)
                    call(rt, ram, ctx, kEffectEnd, {effect}, {});
                break;
            case 5u: // Osmond: the muzzle's flash, the bullets (10 a frame along their facing)
                if (s.hit & (kEventShot | kEventBullet))
                    place(weaponRoot, kTipFrame), aheadOf();
                if ((s.hit & kEventShot) && fx)
                    fire(0xFFFFFFFFu, 0xFFFFFFFFu, own ? frame(weaponRoot, kTipFrame) : 0u, 0xFFFFFFFFu);
                if (s.hit & kEventBullet)
                {
                    const float at[3] = {rdf(ram, pos), rdf(ram, pos + 4u), rdf(ram, pos + 8u)};
                    addShot(ram, kBullet, at, {ahead[0] * 10.0f, 0.0f, ahead[2] * 10.0f}, 1, magic);
                    wearShot(ram, ctx, rt, 5u, 0.5f);
                }
                if ((s.hit & kEventEnd) && fx)
                    call(rt, ram, ctx, kEffectOff, {effect, 0xFFFFFFFFu}, {});
                break;
            }
        }

        // Their own effect, when they play their own body (another character than player 1's).
        uint32_t ownEffect(const uint8_t *ram, const State &s)
        {
            const uint32_t status = rd32(ram, kDungeonInfo);
            if (!status || static_cast<int32_t>(s.chara) == static_cast<int8_t>(rd8(ram, status + 4u)))
                return 0u;
            if (!bodyOf(ram, s) || s.blockChara != s.chara || !rd32(ram, s.block + kBlockEffect))
                return 0u;
            return s.block + kBlockEffect;
        }

        void sendStaging(uint8_t *ram, const R5900Context *ctx, Runtime *rt, uint32_t kind)
        {
            wr32(ram, kTextureManager + 0xCu, 0xFFFFFFFFu); // no current group: it is sent
            call(rt, ram, ctx, kReloadTexture, {kTextureManager, rd32(ram, kTexturePacket), static_cast<uint32_t>(kStaging[kind])}, {});
        }

        // The game draws player 1's weapon effect: the other players' first (each sends its own textures, theirs
        // taken back into the staging group for it).
        RecompiledFunction g_effectDraw = nullptr, g_shotDraw = nullptr;
        void effectDrawHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            if (enabled() && rt->functions.generated(kDunResident) && ctx->r[4].uw[0] == rd32(ram, kNowMainEffect))
                for (uint32_t p = 1; p < kPlayers; ++p)
                {
                    use(p);
                    const State s = load(ram);
                    if (!joined(s))
                        continue;
                    if (const uint32_t effect = ownEffect(ram, s))
                    {
                        retag(ram, parked(p, 2u), kStaging[2]);
                        wr32(ram, kTextureManager + 0xCu, 0xFFFFFFFFu);
                        R5900Context c = *ctx;
                        c.r[4].ud[0] = effect;
                        c.r[31].ud[0] = kReturnSentinel;
                        c.pc = kEffectDraw;
                        c.leaving = false;
                        g_effectDraw(ram, &c, rt);
                        ctx->cycles = c.cycles, ctx->checkpoints = c.checkpoints;
                        retag(ram, kStaging[2], parked(p, 2u));
                    }
                }
            g_effectDraw(ram, ctx, rt);
        }
        // The game draws the player's pebbles (draw__5CSHOT): the other players' first, as it draws them (basefx01's cell
        // for their sling).
        constexpr uint32_t kShotDraw = 0x001ABC40u, kCellModel = 0x001ABB00u; // set3DCellModel(scale, pos, name, u, v, w, h, a)
        constexpr uint32_t kShotTexture = 0x0029B4C8u;  // "basefx01"
        void shotDrawHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            const uint32_t status = rd32(ram, kDungeonInfo);
            if (enabled() && rt->functions.generated(kDunResident) && status)
            {
                const int32_t id = static_cast<int32_t>(weaponOf(ram, status, 1u)) - 300;
                const uint32_t cell = static_cast<uint32_t>(id < 1 ? 0 : id);
                for (uint32_t p = 1; p < kPlayers; ++p)
                {
                    use(p);
                    const uint32_t pos = g_shotScratch();
                    for (uint32_t i = 0; i < kShotCount; ++i)
                    {
                        Shot shot;
                        get(ram, g_shots + i * sizeof shot, &shot, sizeof shot);
                        if (shot.kind != kPebble)
                            continue;
                        wrf(ram, pos, shot.x), wrf(ram, pos + 4u, shot.y), wrf(ram, pos + 8u, shot.z), wrf(ram, pos + 12u, 1.0f);
                        call(rt, ram, ctx, kCellModel, {pos, kShotTexture, (cell & 3u) << 5, (cell >> 2) << 5, 0x20u, 0x20u, 0x80u}, {1.0f});
                    }
                }
            }
            g_shotDraw(ram, ctx, rt);
        }

        // Their own body: their motion state on it, a step poses it and its cloths, drawn in their light with its
        // textures, then their weapon with its own.
        void drawBody(uint8_t *ram, const R5900Context *ctx, Runtime *rt, State &s, uint32_t body, bool playing)
        {
            put(ram, body + kMotionState, s.motionState, kMotionStateSize);
            put(ram, body + kMotionFields, s.motionFields, kMotionFieldsSize);
            put(ram, body + 0xC68u, &s.motion, 4);
            const float rx = rdf(ram, kCharaMain + 0x60u), rz = rdf(ram, kCharaMain + 0x68u);
            call(rt, ram, ctx, kSetPosition, {body}, {s.x, s.y, s.z});
            call(rt, ram, ctx, kSetRotation, {body}, {rx, s.yaw, rz});
            const uint32_t stop = rd32(ram, kMotionStop);
            if (!playing)
                fill(ram, kMotionStop, 1, 1);
            call(rt, ram, ctx, kStep, {body}, {});
            if (rd32(ram, s.block + 12u) != 1u && playing)
            {
                call(rt, ram, ctx, kClothStep, {body, 0xFFFFFFFFu}, {}); // a new body's cloths: at rest first
                wr32(ram, s.block + 12u, 1u);
            }
            call(rt, ram, ctx, kClothStep, {body, 0u}, {});
            put(ram, kMotionStop, &stop, 4);
            get(ram, body + kMotionState, s.motionState, kMotionStateSize);
            get(ram, body + kMotionFields, s.motionFields, kMotionFieldsSize);
            call(rt, ram, ctx, kSetPosition, {body}, {s.x, s.y, s.z});
            const uint32_t saved = g_scratch + 0x180u, packet = rd32(ram, kTexturePacket);
            lightUp(ram, ctx, rt, s, saved);
            // Their textures, taken back into the staging groups for these draws.
            const uint32_t p = ownerOf(s.block);
            retag(ram, parked(p, 0u), kStaging[0]);
            sendStaging(ram, ctx, rt, 0u);
            call(rt, ram, ctx, kDraw, {body}, {});
            retag(ram, kStaging[0], parked(p, 0u));
            const uint32_t weapon = s.block + kBlockWeapon;
            if (rd32(ram, weapon + 0xBCu))
            {
                call(rt, ram, ctx, kStep, {weapon}, {});
                retag(ram, parked(p, 1u), kStaging[1]);
                sendStaging(ram, ctx, rt, 1u);
                call(rt, ram, ctx, kDraw, {weapon}, {});
                retag(ram, kStaging[1], parked(p, 1u));
            }
            if (playing)
                strike(ram, ctx, rt, s, body, rd32(ram, weapon + 0xBCu) ? weapon : 0u, ownEffect(ram, s), true);
            call(rt, ram, ctx, kReloadTexture, {kTextureManager, packet, kCharaTextures}, {});
            call(rt, ram, ctx, kSetAmbient, {saved}, {});
        }

        // One frame of player g_player (1-3): stepped in free play, then drawn. A player gone (they left the session, or
        // their pad went) is no longer stepped, drawn or gone for; back, they appear beside player 1 as they were.
        void second(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            State s = load(ram);
            if (!present(rt, g_player))
            {
                if (joined(s))
                {
                    s.active = 0u, s.swing = 0u, s.act = 0u;
                    fill(ram, g_shots, 0, kShotCount * sizeof(Shot));
                    store(ram, s);
                }
                return;
            }
            const bool playing = freePlay(ram);
            if (playing)
                step(ram, ctx, rt, s);
            if (!joined(s))
                return;
            if (const uint32_t body = ensureBody(ram, ctx, rt, s))
            {
                drawBody(ram, ctx, rt, s, body, playing);
                if (const uint32_t effect = ownEffect(ram, s); effect && playing)
                    call(rt, ram, ctx, kEffectStep, {effect}, {}); // the game steps player 1's (motionDrive)
                store(ram, s);
                return;
            }
            uint8_t toan[kSize];
            get(ram, kCharaMain, toan, kSize);
            const float x = rdf(ram, kCharaMain + 0x10u), y = rdf(ram, kCharaMain + 0x14u), z = rdf(ram, kCharaMain + 0x18u);
            const float rx = rdf(ram, kCharaMain + 0x60u), ry = rdf(ram, kCharaMain + 0x64u), rz = rdf(ram, kCharaMain + 0x68u);
            const uint32_t stop = rd32(ram, kMotionStop);
            constexpr uint32_t clothSize = kClothEnd - kClothBegin;
            uint32_t cloth[kCloths];
            cloths(ram, cloth);
            static std::vector<uint8_t> toanCloth(kCloths * clothSize);
            for (uint32_t i = 0; i < kCloths; ++i)
                if (cloth[i])
                    get(ram, cloth[i] + kClothBegin, toanCloth.data() + i * clothSize, clothSize);

            // The second player: its place, its motion state, its cloths; a step poses the tree and the cloth follows
            // (both run their time while the game plays: out of free play they hold, as Toan's do), then it is drawn.
            put(ram, kCharaMain + kMotionState, s.motionState, kMotionStateSize);
            put(ram, kCharaMain + kMotionFields, s.motionFields, kMotionFieldsSize);
            put(ram, kCharaMain + 0xC68u, &s.motion, 4);
            call(rt, ram, ctx, kSetPosition, {kCharaMain}, {s.x, s.y, s.z});
            call(rt, ram, ctx, kSetRotation, {kCharaMain}, {rx, s.yaw, rz});
            if (!playing)
                fill(ram, kMotionStop, 1, 1);
            call(rt, ram, ctx, kStep, {kCharaMain}, {});
            if (s.clothValid)
                for (uint32_t i = 0; i < kCloths; ++i)
                    if (cloth[i])
                        copy(ram, cloth[i] + kClothBegin, g_clothArea + i * clothSize, clothSize);
            if (!s.clothValid && playing)
            {
                call(rt, ram, ctx, kClothStep, {kCharaMain, 0xFFFFFFFFu}, {});
                s.clothValid = 1u;
            }
            call(rt, ram, ctx, kClothStep, {kCharaMain, 0u}, {});
            put(ram, kMotionStop, &stop, 4);
            get(ram, kCharaMain + kMotionState, s.motionState, kMotionStateSize);
            get(ram, kCharaMain + kMotionFields, s.motionFields, kMotionFieldsSize);
            if (s.clothValid)
                for (uint32_t i = 0; i < kCloths; ++i)
                    if (cloth[i])
                        copy(ram, g_clothArea + i * clothSize, cloth[i] + kClothBegin, clothSize);
            store(ram, s);
            // ClothStep may have moved the object (it reads the root's world place back): the second player's place.
            call(rt, ram, ctx, kSetPosition, {kCharaMain}, {s.x, s.y, s.z});
            const uint32_t toanLight = g_scratch + 0x180u;
            lightUp(ram, ctx, rt, s, toanLight);
            call(rt, ram, ctx, kDraw, {kCharaMain}, {});
            // Their weapon, in their hand (as Draw_MainUnit draws Toan's: its textures, its Draw), then Toan's textures
            // back for his own draw.
            const uint32_t weapon = rd32(ram, kWeapon);
            if (weapon && rd32(ram, weapon + 0xBCu) && rd32(ram, kWeaponShown))
            {
                const uint32_t packet = rd32(ram, kTexturePacket);
                call(rt, ram, ctx, kReloadTexture, {kTextureManager, packet, kWeaponTextures}, {});
                call(rt, ram, ctx, rd32(ram, rd32(ram, weapon + 0xA0u) + 0xACu), {weapon}, {});
                call(rt, ram, ctx, kReloadTexture, {kTextureManager, packet, kCharaTextures}, {});
            }
            if (playing)
            {
                // Player 1's character: player 1's weapon and effect.
                const bool shown = weapon && rd32(ram, weapon + 0xBCu) && rd32(ram, kWeaponShown);
                strike(ram, ctx, rt, s, kCharaMain, shown ? weapon : 0u, rd32(ram, kNowMainEffect), false);
            }
            call(rt, ram, ctx, kSetAmbient, {toanLight}, {}); // Toan's light back for his own draw
            for (uint32_t i = 0; i < kCloths; ++i)
                if (cloth[i])
                    put(ram, cloth[i] + kClothBegin, toanCloth.data() + i * clothSize, clothSize);

            // Toan back: his object as it was, his place, and his pose as the game made it this frame, from the motion
            // state its Step started from (without it: his state now, one frame on), with time held (the object once
            // more afterwards: that step's other effects, fades and sound timers, are undone).
            put(ram, kCharaMain, toan, kSize);
            if (const Shared h = loadShared(ram); h.toanValid)
            {
                put(ram, kCharaMain + kMotionState, h.toanState, kMotionStateSize);
                put(ram, kCharaMain + kMotionFields, h.toanFields, kMotionFieldsSize);
            }
            call(rt, ram, ctx, kSetPosition, {kCharaMain}, {x, y, z});
            call(rt, ram, ctx, kSetRotation, {kCharaMain}, {rx, ry, rz});
            fill(ram, kMotionStop, 1, 1);
            call(rt, ram, ctx, kStep, {kCharaMain}, {});
            put(ram, kMotionStop, &stop, 4);
            put(ram, kCharaMain, toan, kSize);
            store(ram, s);
        }
    }

    namespace
    {
        // A player's gauge: Toan's heart row as topStatusInfo draws it (its sprites, bar and numbers), lower, with their
        // number before it.
        void gauge(uint8_t *ram, const R5900Context *ctx, Runtime *rt, int32_t y, const State &s, uint32_t number)
        {
            const uint32_t status = rd32(ram, kDungeonInfo);
            if (!status)
                return;
            constexpr uint32_t packet = 0u; // as topStatusInfo passes it: the sprites go to the game's packet
            const uint32_t character = s.chara < 6u ? s.chara : 0u;
            const float max = static_cast<float>(std::max<int32_t>(1, rd16s(ram, status + character * 2u + 6u)));
            const float now = static_cast<float>(std::min<int32_t>(s.life, static_cast<int32_t>(max)));
            uint32_t frame = 0, slash = 0;
            call(rt, ram, ctx, kGetTexture, {kTextureManager, kStatusTexture, 0xFFFFFFFFu}, {}, &frame);
            call(rt, ram, ctx, kGetTexture, {kTextureManager, kSlashTexture, 0xFFFFFFFFu}, {}, &slash);
            if (!frame || !slash)
                return;
            const float scale = rdf(ram, kGaugeScale);
            const int32_t width = std::max(2, static_cast<int32_t>(scale * max));
            const int32_t pieces = std::max(2, (width >> 2) + 1);
            const uint32_t alpha = rdf(ram, kAlarmLevel) * max < now ? 0x80u : (rd32(ram, kAlarmRate) & 0xFFu);
            uint32_t pal = 0, pal2 = 0;
            call(rt, ram, ctx, kStatusPal, {0u}, {max, now}, &pal);
            call(rt, ram, ctx, kStatusPal2, {0u}, {max, now}, &pal2);
            const uint32_t dst = g_scratch + 0x140u, src = g_scratch + 0x150u;
            const auto rect = [&](uint32_t at, int32_t x, int32_t ry, int32_t w, int32_t h) {
                const int32_t v[4] = {x, ry, w, h};
                put(ram, at, v, sizeof v);
            };
            const auto sprite = [&](uint32_t texture, int32_t x, int32_t ry, int32_t w, int32_t h, int32_t u, int32_t v) {
                rect(dst, x, ry, w, h), rect(src, u, v, w, h);
                call(rt, ram, ctx, kSprite, {packet, texture, dst, src, alpha}, {});
            };
            const int32_t top = y - 10;
            sprite(frame, 0x30, top, 4, 0x10, 0x68, 0x70);
            for (int32_t i = 0; i < pieces - 2; ++i)
                sprite(frame, i * 4 + 0x34, top, 4, 0x10, 0x6C, 0x70);
            const int32_t end = (pieces - 1) * 4;
            sprite(frame, end + 0x30, top, 4, 0x10, 0x70, 0x70);
            if (now > 0.0f && pal && pal2)
            {
                rect(dst, 0x34, top + 5, static_cast<int32_t>(scale * now) - 2, 6);
                call(rt, ram, ctx, kSpriteC4, {packet, dst, pal, pal2, pal, pal2}, {});
            }
            int32_t x = end + 0x38;
            uint32_t digits = 0;
            call(rt, ram, ctx, kValuePrint, {static_cast<uint32_t>(x), static_cast<uint32_t>(top + 7), static_cast<uint32_t>(now), 0u, alpha}, {}, &digits);
            x += static_cast<int32_t>(digits) * 10;
            sprite(slash, x, top + 7, 0xC, 0xC, 0x78, 0xB0);
            call(rt, ram, ctx, kValuePrint, {static_cast<uint32_t>(x + 10), static_cast<uint32_t>(top + 7), static_cast<uint32_t>(max), 0u, alpha}, {});
            sprite(frame, 0x20, top, 0x10, 0x10, 0x40, 0xA0); // the heart
            sprite(slash, 0x13, top + 3, 0xC, 0xC, static_cast<int32_t>(number) * 0xC, 0xB0); // whose: ValuePrint's digit
        }

        // The camera on both players: the follow point between them, drawn back as they part.
        constexpr uint32_t kFollowStep = 0x001247D0u;                     // CCameraFollow::Step(int)
        constexpr float kHalfView = 0.36f;    // the picture's half width over the distance (about 28 at 80)
        constexpr float kFrameMargin = 15.0f; // room kept around the players
        constexpr float kFarthest = 220.0f;   // the farthest it goes (the leash is 300)
        constexpr float kPullBack = 0.5f;     // of that drawn back, and as much risen: a steeper view, over the walls of
        constexpr float kRise = 1.0f;         // the narrow caves rather than into them
        constexpr float kEase = 0.08f;        // of the way to the wanted distance a frame
        void ownReach(uint8_t *ram, const R5900Context *ctx, Runtime *rt); // below: each player's own view
        RecompiledFunction g_followStep = nullptr;
        void followStepHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            const uint32_t camera = ctx->r[4].uw[0];
            if (camera == kCamera && enabled() && rt->functions.generated(kDunResident) && freePlay(ram) &&
                rd32(ram, camera + 0x2E0u) != 0u)
            {
                Shared h = loadShared(ram);
                // The players in the picture: player 1 and those in, their box's middle the follow point.
                const float tx = rdf(ram, kCharaMain + 0x10u), ty = rdf(ram, kCharaMain + 0x14u), tz = rdf(ram, kCharaMain + 0x18u);
                float lo[3] = {tx, ty, tz}, hi[3] = {tx, ty, tz};
                bool any = false;
                for (uint32_t p = 1; p < kPlayers; ++p)
                    if (const State s = stateOf(ram, p); joined(s))
                    {
                        any = true;
                        const float at[3] = {s.x, s.y, s.z};
                        for (int i = 0; i < 3; ++i)
                            lo[i] = std::min(lo[i], at[i]), hi[i] = std::max(hi[i], at[i]);
                    }
                if (any || h.back > 0.0f)
                {
                    // All gone: the camera eases back in.
                    const float ox = (lo[0] + hi[0]) / 2.0f - tx, oy = (lo[1] + hi[1]) / 2.0f - ty, oz = (lo[2] + hi[2]) / 2.0f - tz;
                    const float ex = (hi[0] - lo[0]) / 2.0f, ez = (hi[2] - lo[2]) / 2.0f;
                    const float apart = std::sqrt(ex * ex + ez * ez);
                    const float wanted = std::min((apart + kFrameMargin) / kHalfView, kFarthest);
                    const float distance = rdf(ram, camera + 0x2D0u);
                    h.back += (std::max(any ? wanted - distance : 0.0f, 0.0f) - h.back) * kEase;
                    if (h.back < 0.01f)
                        h.back = 0.0f;
                    storeShared(ram, h);
                    // The game's own follow point, distance and height (its auto camera works from them each frame):
                    // ours only for this step's placing of the camera, then the game's again.
                    uint8_t kept[0x18];
                    get(ram, camera + 0x2C0u, kept, sizeof kept);
                    wrf(ram, camera + 0x2C0u, rdf(ram, camera + 0x2C0u) + ox);
                    wrf(ram, camera + 0x2C4u, rdf(ram, camera + 0x2C4u) + oy);
                    wrf(ram, camera + 0x2C8u, rdf(ram, camera + 0x2C8u) + oz);
                    wrf(ram, camera + 0x2D0u, distance + h.back * kPullBack);
                    wrf(ram, camera + 0x2D4u, rdf(ram, camera + 0x2D4u) + h.back * kRise);
                    R5900Context c = *ctx;
                    c.r[31].ud[0] = kReturnSentinel;
                    c.pc = kFollowStep;
                    c.leaving = false;
                    g_followStep(ram, &c, rt);
                    put(ram, camera + 0x2C0u, kept, sizeof kept);
                    ctx->cycles = c.cycles, ctx->checkpoints = c.checkpoints;
                    ctx->pc = ctx->r[31].uw[0];
                    if (c.pc == kReturnSentinel && !c.leaving)
                        ownReach(ram, ctx, rt);
                    return;
                }
            }
            const uint32_t back = ctx->r[31].uw[0];
            g_followStep(ram, ctx, rt);
            if (camera == kCamera && enabled() && rt->functions.generated(kDunResident) && !ctx->leaving && ctx->pc == back)
                ownReach(ram, ctx, rt);
        }

        // Each PC's own view (dc_native's ViewProvider): online, the picture follows this PC's player. The game's camera
        // stays the shared one above (it is the game's: its memory is the same on every PC, and the sticks go by it);
        // only the picture is drawn from another eye, looking the same way: behind this PC's player, at the distance the
        // shared camera has before it is drawn back. Looking the same way, from a point within the shared view, it sees
        // only what the shared view holds, which the game draws.
        constexpr float kOwnMargin = 3.0f, kOwnWallNearest = 6.0f; // in front of a wall, as dc_camera's
        int (*g_localPlayer)() = nullptr;
        int ownPlayer()
        {
            static const int forced = [] {
                const char *v = std::getenv("DC_OWN_VIEW");
                return v && *v >= '0' && *v <= '4' && !v[1] ? *v - '1' : -2; // -1: off ("0"), -2: as the session says
            }();
            if (forced != -2)
                return forced;
            return bozo::net::live() && g_localPlayer ? g_localPlayer() : -1;
        }
        // Player p's own eye: what it looks at (the shared camera's look point moved as far as p is from the follow
        // point), the way back to the eye (the shared camera's, a unit vector) and how far: the game's own distance
        // (+0x2D0, which followStepHook only lends more for its step). False when p is not playing or the dungeon's
        // camera is not in use.
        struct OwnEye
        {
            float look[3], back[3], distance;
        };
        bool ownEye(const uint8_t *ram, uint32_t p, OwnEye &out)
        {
            if (p >= kPlayers || !freePlay(ram) || rd32(ram, kCamera + 0x2E0u) == 0u)
                return false;
            const float tx = rdf(ram, kCharaMain + 0x10u), ty = rdf(ram, kCharaMain + 0x14u), tz = rdf(ram, kCharaMain + 0x18u);
            float lo[3] = {tx, ty, tz}, hi[3] = {tx, ty, tz}, own[3] = {tx, ty, tz};
            bool mine = p == 0u;
            for (uint32_t q = 1; q < kPlayers; ++q)
                if (const State s = stateOf(ram, q); joined(s))
                {
                    const float at[3] = {s.x, s.y, s.z};
                    for (int i = 0; i < 3; ++i)
                        lo[i] = std::min(lo[i], at[i]), hi[i] = std::max(hi[i], at[i]);
                    if (q == p)
                        own[0] = s.x, own[1] = s.y, own[2] = s.z, mine = true;
                }
            if (!mine)
                return false;
            const float eye[3] = {rdf(ram, kCamera + 0x260u), rdf(ram, kCamera + 0x264u), rdf(ram, kCamera + 0x268u)};
            const float look[3] = {rdf(ram, kCamera + 0x270u), rdf(ram, kCamera + 0x274u), rdf(ram, kCamera + 0x278u)};
            const float d[3] = {eye[0] - look[0], eye[1] - look[1], eye[2] - look[2]};
            const float length = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
            if (!(length > 1e-3f) || !std::isfinite(length))
                return false;
            const float gameDistance = rdf(ram, kCamera + 0x2D0u);
            out.distance = std::isfinite(gameDistance) && gameDistance > kOwnWallNearest ? std::min(length, gameDistance) : length;
            for (int i = 0; i < 3; ++i)
                out.look[i] = look[i] + own[i] - (lo[i] + hi[i]) / 2.0f, out.back[i] = d[i] / length;
            return true;
        }
        // Player k's eye, as a move of the shared camera's: `reach` the most it may be from what it looks at (0: no limit).
        bool eyeShift(const uint8_t *ram, uint32_t k, float reach, float shift[3])
        {
            OwnEye e;
            if (!ownEye(ram, k, e))
                return false;
            const float distance = reach > 0.0f ? std::min(e.distance, reach) : e.distance;
            for (int i = 0; i < 3; ++i)
                shift[i] = e.look[i] + e.back[i] * distance - rdf(ram, kCamera + 0x260u + static_cast<uint32_t>(i) * 4u);
            return true;
        }
        // The simulation's part, after the camera's step, the same on every PC: how far each player's eye may go before a
        // wall (dc_camera's test, the floor's walls), kept in the shared area for the picture.
        void ownReach(uint8_t *ram, const R5900Context *ctx, Runtime *rt)
        {
            Shared h = loadShared(ram);
            for (uint32_t p = 0; p < kPlayers; ++p)
            {
                h.reach[p] = 0.0f;
                OwnEye e;
                if (!ownEye(ram, p, e))
                    continue;
                float to[3];
                for (int i = 0; i < 3; ++i)
                    to[i] = e.look[i] + e.back[i] * e.distance;
                const float wall = dc::camera::wallAlong(ram, ctx, rt, e.look, to);
                if (wall < 1.0f)
                    h.reach[p] = std::max(kOwnWallNearest, wall * e.distance - kOwnMargin);
            }
            h.views = 0u;
            for (uint32_t p = 0; p < kPlayers; ++p)
                if (eyeShift(ram, p, h.reach[p], h.view[p]))
                    h.views |= 1u << p;
            storeShared(ram, h);
        }
        // The picture's part (dc_native's ViewProvider): this PC's player's eye.
        bool ownView(const uint8_t *ram, float shift[3])
        {
            const int k = ownPlayer();
            if (k < 0 || !enabled())
                return false;
            Shared h;
            get(ram, kShared, &h, sizeof h);
            return eyeShift(ram, static_cast<uint32_t>(k), h.magic == kMagic ? h.reach[k] : 0.0f, shift);
        }
        // The game's part (dc_native's CullViews): every player's eye, as the camera's step left them (ownReach), on
        // every PC alike (online, or any own view asked for by DC_OWN_VIEW): the game leaves out only what none sees.
        int ownViews(const uint8_t *ram, float (*shifts)[3])
        {
            if (!enabled() || (!bozo::net::live() && ownPlayer() < 0) || !freePlay(ram) || rd32(ram, kCamera + 0x2E0u) == 0u)
                return 0;
            Shared h;
            get(ram, kShared, &h, sizeof h);
            if (h.magic != kMagic)
                return 0;
            int n = 0;
            for (uint32_t k = 0; k < kPlayers; ++k)
                if (h.views & (1u << k))
                    std::memcpy(shifts[n++], h.view[k], sizeof h.view[k]);
            return n;
        }

        RecompiledFunction g_topStatus = nullptr;
        void topStatusHook(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            if (enabled() && rt->functions.generated(kDunResident))
            {
                // Under widescreen they go to the left edge with Toan's rows; a row each, in the players' order.
                int32_t row = kGaugeRow;
                for (uint32_t p = 1; p < kPlayers; ++p)
                {
                    use(p);
                    const State s = load(ram);
                    if (!joined(s) || !s.lifeSet)
                        continue;
                    dc::native::setStatusBlock(true);
                    gauge(ram, ctx, rt, static_cast<int32_t>(ctx->r[4].uw[0]) + row, s, p + 1u);
                    dc::native::setStatusBlock(false);
                    row += kGaugeStep;
                }
            }
            g_topStatus(ram, ctx, rt);
        }
    }

    bool enabled()
    {
        static const bool probe = [] {
            const char *v = std::getenv("DC_COOP");
            return v && *v == '1';
        }();
        return probe || bozo::net::live();
    }

    void setLocalPlayer(int (*localPlayer)()) { g_localPlayer = localPlayer; }

    void setHome(uint8_t *(*home)(uint8_t *ram, uint32_t address), uint8_t *(*span)(uint32_t address, uint32_t size))
    {
        g_home = home, g_span = span;
    }

    void install(Runtime &runtime, bozo::port::Registry &registry, RecompiledFunction (*original)(Runtime &, uint32_t))
    {
        const auto resolve = [&](uint32_t address) {
            return original ? original(runtime, address) : runtime.functions.generated(address);
        };
        dc::native::setViewProvider(&ownView);
        dc::native::setCullViews(&ownViews);
        g_draw = registry.find(kDraw);
        if (!g_draw)
            g_draw = resolve(kDraw);
        g_step = registry.find(kStep);
        if (!g_step)
            g_step = resolve(kStep);
        g_shadow = registry.find(kDrawShadow);
        if (!g_shadow)
            g_shadow = resolve(kDrawShadow);
        if (g_draw && g_step && g_shadow)
        {
            registry.registerFunction(kDraw, &drawHook);
            registry.registerFunction(kStep, &stepHook);
            registry.registerFunction(kDrawShadow, &shadowHook);
        }
        // After dc::camera's hook (walls): it pulls in what this one pushed back.
        g_followStep = registry.find(kFollowStep);
        if (!g_followStep)
            g_followStep = resolve(kFollowStep);
        if (g_followStep)
            registry.registerFunction(kFollowStep, &followStepHook);
        g_effectDraw = registry.find(kEffectDraw);
        if (!g_effectDraw)
            g_effectDraw = resolve(kEffectDraw);
        if (g_effectDraw)
            registry.registerFunction(kEffectDraw, &effectDrawHook);
        g_shotDraw = registry.find(kShotDraw);
        if (!g_shotDraw)
            g_shotDraw = resolve(kShotDraw);
        if (g_shotDraw)
            registry.registerFunction(kShotDraw, &shotDrawHook);
        g_topStatus = registry.find(kTopStatus);
        if (!g_topStatus)
            g_topStatus = resolve(kTopStatus);
        if (g_topStatus)
            registry.registerFunction(kTopStatus, &topStatusHook);
        // After dc::cheats' (infinite durability): its wear runs for the others' weapons too.
        g_wear = registry.find(kWear);
        if (!g_wear)
            g_wear = resolve(kWear);
        if (g_wear)
            registry.registerFunction(kWear, &wearHook);
        g_addKills = registry.find(kAddKills);
        if (!g_addKills)
            g_addKills = resolve(kAddKills);
        if (g_addKills)
            registry.registerFunction(kAddKills, &killHook);
        g_lostGateKey = registry.find(kLostGateKey);
        if (!g_lostGateKey)
            g_lostGateKey = resolve(kLostGateKey);
        if (g_lostGateKey)
            registry.registerFunction(kLostGateKey, &lostGateKeyHook);
        constexpr RecompiledFunction hooks[kBuiltinCount] = {&builtinHook<0>, &builtinHook<1>, &builtinHook<2>};
        for (uint32_t i = 0; i < kBuiltinCount; ++i)
        {
            g_builtin[i] = registry.find(kBuiltins[i]);
            if (!g_builtin[i])
                g_builtin[i] = resolve(kBuiltins[i]);
            if (g_builtin[i])
                registry.registerFunction(kBuiltins[i], hooks[i]);
        }
    }
}
