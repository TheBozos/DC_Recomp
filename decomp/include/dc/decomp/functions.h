// Dark Cloud decompilation: the game's functions, to call (game.h, Function): `CObject_SetPosition(object, x, y, z);`.
// Named by their symbols, with the parameters the routines and every call to them agree on.
#pragma once

#include "dc/decomp/game.h"

namespace dc::decomp
{
    struct ActSeq;
    struct BtObjHandle;
    struct BtShotEffect;
    struct C3DSprite;
    struct CActionSeq;
    struct CBombEffect;
    struct CBound;
    struct CCamera;
    struct CCameraFollow;
    struct CCandleEffect;
    struct CCharacter;
    struct CCloth;
    struct CCollisionMDT;
    struct CDataAlloc2;
    struct CDngStatusData;
    struct CDungeonEvent;
    struct CDungeonEventData;
    struct CEditArea;
    struct CEditGround;
    struct CFish;
    struct CFrame;
    struct CFrameVu1;
    struct CGroundWater;
    struct CHitMark;
    struct CMajinBeem;
    struct CMapObject;
    struct CMapParts;
    struct CMenuCursor;
    struct CRunEffect;
    struct CRunScript;
    struct CSaveData;
    struct CShotEffect;
    struct CStockItem;
    struct CTexAnimeData;
    struct CTexture;
    struct CTextureBlock;
    struct CVisualMDTVu1;
    struct CVisualVu1;
    struct CategoryAttr;
    struct ClsMes;
    struct DngTrapCircle;
    struct EdEventPoint;
    struct EdSprite;
    struct EditPartFunction;
    struct FVector;
    struct FishExchangeItem;
    struct ItemInfo;
    struct DngNpc;
    struct MdtHeader;
    struct MenuIconInfo;
    struct MenuWeaponModelRef;
    struct MotionInfo;
    struct MotionSlot;
    struct NameTree;
    struct NpcSeq;
    struct ObjAnimeSeq;
    struct PtsInfo;
    struct ReadBGRequest;
    struct SaveFishRank;
    struct SaveGrdNpc;
    struct SaveGround;
    struct SavePartInfo;
    struct SeTableEntry;
    struct SoundSrc;
    struct SpriteRgba;
    struct TownPartsRecord;
    struct UseItemData;
    struct WeaponData;
    struct WeaponHave;
}

namespace dc::game::functions
{
    using namespace decomp;

    inline constexpr Function<0x1000c0, int(Double, Double)> game_dpfeq{}; // _dpfeq
    inline constexpr Function<0x1000f0, int(Double, Double)> game_dpfne{}; // _dpfne
    inline constexpr Function<0x100110, int(Double, Double)> game_dpflt{}; // _dpflt
    inline constexpr Function<0x100130, int(Double, Double)> game_dpfle{}; // _dpfle
    inline constexpr Function<0x100160, int(Double, Double)> game_dpfgt{}; // _dpfgt
    inline constexpr Function<0x100180, int(Double, Double)> game_dpfge{}; // _dpfge
    inline constexpr Function<0x1001c8, int(int)> abs{}; // abs
    inline constexpr Function<0x1001e0, void(Address, int)> game_assert{}; // __assert
    inline constexpr Function<0x100218, Double(Address)> atof{}; // atof
    inline constexpr Function<0x100238, int(Address)> atoi{}; // atoi
    inline constexpr Function<0x101770, int(int)> game_exit2{}; // exit
    inline constexpr Function<0x101820, void(int)> fflush{}; // fflush
    inline constexpr Variadic<0x101bb8, void(Address, Address)> fprintf{}; // fprintf
    inline constexpr Function<0x103318, int(Address, Address, int)> memcmp{}; // memcmp
    inline constexpr Function<0x1033b0, int(Address, Address, int)> memcpy{}; // at_1033b0
    inline constexpr Function<0x103568, void(Address, int, int)> memset{}; // at_103568
    inline constexpr Variadic<0x104698, int(Address)> printf{}; // at_104698
    inline constexpr Function<0x1046e8, void(int)> srand{}; // at_1046e8
    inline constexpr Function<0x1046f8, int()> rand{}; // at_1046f8
    inline constexpr Variadic<0x105058, int(Address, Address)> sprintf{}; // at_105058
    inline constexpr Function<0x105238, int(Address, Address)> strcasecmp{}; // strcasecmp
    inline constexpr Function<0x1052f0, int(Address, Address)> strcat{}; // strcat
    inline constexpr Function<0x105420, int(Address, Address)> strcmp{}; // at_105420
    inline constexpr Function<0x105568, int(Address, Address)> strcpy{}; // at_105568
    inline constexpr Function<0x105680, int(Address)> strlen{}; // at_105680
    inline constexpr Function<0x1057b8, int(Address, Address, int)> strncmp{}; // strncmp
    inline constexpr Function<0x105970, void(Address, Address, int)> strncpy{}; // strncpy
    inline constexpr Function<0x106a88, int(Address, Address)> strtok{}; // strtok
    inline constexpr Function<0x109ca8, int(Address, Address)> sceCdSearchFile{}; // at_109ca8
    inline constexpr Function<0x10a4c0, int(int, int, int, int)> sceCdRead{}; // at_10a4c0
    inline constexpr Function<0x10ad98, int(int)> at_10ad98{}; // at_10ad98
    inline constexpr Function<0x10b010, void(int)> at_10b010{}; // at_10b010
    inline constexpr Function<0x10b4f0, int()> sceCdBreak{}; // at_10b4f0
    inline constexpr Function<0x10b6f8, int()> sceCdGetError{}; // at_10b6f8
    inline constexpr Function<0x10b950, void(int)> at_10b950{}; // at_10b950
    inline constexpr Function<0x10c3a8, int(int)> sceDmaGetChan{}; // at_10c3a8
    inline constexpr Function<0x10c3d0, void(int)> sceDmaReset{}; // at_10c3d0
    inline constexpr Function<0x10c4c0, void(int)> sceDmaPutEnv{}; // at_10c4c0
    inline constexpr Function<0x10c698, void(int)> sceDmaGetEnv{}; // at_10c698
    inline constexpr Function<0x10c6f8, void(int, int)> sceDmaSend{}; // at_10c6f8
    inline constexpr Function<0x10e640, int(Float)> game_fixunssfdi{}; // __fixunssfdi
    inline constexpr Function<0x10fdb8, Double(Double, Double)> dpadd{}; // dpadd
    inline constexpr Function<0x10fe10, Double(Double, Double)> dpsub{}; // dpsub
    inline constexpr Function<0x10fe78, Double(Double, Double)> dpmul{}; // dpmul
    inline constexpr Function<0x110120, Double(Double, Double)> dpdiv{}; // dpdiv
    inline constexpr Function<0x1103f0, Double(int)> litodp{}; // litodp
    inline constexpr Function<0x1104a8, int(Double)> dptoli{}; // dptoli
    inline constexpr Function<0x110648, Float(Double)> dptofp{}; // dptofp
    inline constexpr Function<0x1110b0, int(Float)> fptosi{}; // fptosi
    inline constexpr Function<0x111140, int(Float)> fptoui{}; // fptoui
    inline constexpr Function<0x111240, Double(Float)> fptodp{}; // fptodp
    inline constexpr Function<0x1122b0, void(int, int, int, int)> at_1122b0{}; // at_1122b0
    inline constexpr Function<0x1123d0, void()> sceGsResetPath{}; // at_1123d0
    inline constexpr Function<0x112ea0, void(Address, int)> sceGsSwapDBuff{}; // sceGsSwapDBuff
    inline constexpr Function<0x112f00, int()> sceGsSyncV{}; // at_112f00
    inline constexpr Function<0x112f98, void(int)> sceGsSyncPath{}; // at_112f98
    inline constexpr Function<0x1132b0, void(Address, int, int, int, int, int, int, int)> sceGsSetDefLoadImage{}; // at_1132b0
    inline constexpr Function<0x113498, void(Address, int, int, int, int, int, int, int)> sceGsSetDefStoreImage{}; // at_113498
    inline constexpr Function<0x1135d8, void(Address, Address)> sceGsExecLoadImage{}; // at_1135d8
    inline constexpr Function<0x113758, void(Address, Address)> sceGsExecStoreImage{}; // at_113758
    inline constexpr Function<0x113de8, void(int)> at_113de8{}; // at_113de8
    inline constexpr Function<0x113e48, void(Address, int, int, int)> sceGsSetHalfOffset{}; // sceGsSetHalfOffset
    inline constexpr Function<0x114180, void()> iTerminateThread{}; // iTerminateThread
    inline constexpr Function<0x1142a0, int()> _iSuspendThread{}; // _iSuspendThread
    inline constexpr Function<0x1142c0, void()> iResumeThread{}; // iResumeThread
    inline constexpr Function<0x1145a0, void()> FlushCache{}; // at_1145a0
    inline constexpr Function<0x1145d0, void()> iFlushCache{}; // at_1145d0
    inline constexpr Function<0x114b30, void(int, int)> game_sceSDC{}; // _sceSDC
    inline constexpr Function<0x114bd8, void()> SyncDCache{}; // SyncDCache
    inline constexpr Function<0x114c50, void(int a0, int a1)> iSyncDCache{}; // iSyncDCache
    inline constexpr Function<0x114c68, void(int, int)> game_sceIDC{}; // _sceIDC
    inline constexpr Function<0x114d10, void()> InvalidDCache{}; // InvalidDCache
    inline constexpr Function<0x114d88, void(int a0, int a1)> iInvalidDCache{}; // iInvalidDCache
    inline constexpr Function<0x115328, void()> iSuspendThread{}; // iSuspendThread
    inline constexpr Function<0x115aa8, void()> kputchar{}; // kputchar
    inline constexpr Function<0x116c48, void()> at_116c48{}; // at_116c48
    inline constexpr Function<0x117de0, void()> at_117de0{}; // at_117de0
    inline constexpr Variadic<0x117e18, int(Address, int)> sceOpen{}; // at_117e18
    inline constexpr Function<0x117fd8, void(int)> sceClose{}; // at_117fd8
    inline constexpr Function<0x1180d0, int(int, int, int)> at_1180d0{}; // at_1180d0
    inline constexpr Function<0x1182b8, void(int, int, int)> sceRead{}; // at_1182b8
    inline constexpr Function<0x118460, void(int, int, int)> sceWrite{}; // at_118460
    inline constexpr Function<0x118888, void()> sceSifInitIopHeap{}; // at_118888
    inline constexpr Function<0x118910, int(int)> sceSifAllocIopHeap{}; // at_118910
    inline constexpr Function<0x118980, void(int)> sceSifFreeIopHeap{}; // at_118980
    inline constexpr Function<0x119078, int(Address, int, int)> at_119078{}; // at_119078
    inline constexpr Function<0x119510, int()> at_119510{}; // at_119510
    inline constexpr Function<0x119558, int(Address)> at_119558{}; // at_119558
    inline constexpr Function<0x11bd78, void(Float unused, Float unused2)> __kernel_cosf{}; // __kernel_cosf
    inline constexpr Function<0x11c820, void(int unused, Float unused2, Float unused3)> __kernel_sinf{}; // __kernel_sinf
    inline constexpr Function<0x11cfd0, Double(Double)> cos{}; // cos
    inline constexpr Function<0x11d310, Double(Double)> sin{}; // sin
    inline constexpr Function<0x11d6b0, Float(Float)> cosf{}; // cosf
    inline constexpr Function<0x11d8a0, Float(Float)> sinf{}; // sinf
    inline constexpr Function<0x11d990, Float(Float)> tanf{}; // tanf
    inline constexpr Function<0x11da18, Double(Double, Double)> atan2{}; // atan2
    inline constexpr Function<0x11db30, Double(Double)> sqrt{}; // sqrt
    inline constexpr Function<0x11dc40, Float(Float)> acosf{}; // acosf
    inline constexpr Function<0x11dd40, Float(Float, Float)> atan2f{}; // atan2f
    inline constexpr Function<0x11de68, Float(Float)> sqrtf{}; // sqrtf
    inline constexpr Function<0x11df80, int()> sceMcInit{}; // at_11df80
    inline constexpr Function<0x11e218, int(int, int, Address, int)> sceMcOpen{}; // at_11e218
    inline constexpr Function<0x11e300, int(int, int, int)> at_11e300{}; // at_11e300
    inline constexpr Function<0x11e338, int(int)> sceMcClose{}; // at_11e338
    inline constexpr Function<0x11e4e8, int(int, int, int)> sceMcRead{}; // at_11e4e8
    inline constexpr Function<0x11e5c0, int(int, int, int)> sceMcWrite{}; // at_11e5c0
    inline constexpr Function<0x11e700, int(int, Address, Address)> sceMcSync{}; // at_11e700
    inline constexpr Function<0x11e840, int(int, int, Address, Address, Address)> sceMcGetInfo{}; // at_11e840
    inline constexpr Function<0x11e978, int(int, int, Address, int, int, Address)> sceMcGetDir{}; // at_11e978
    inline constexpr Function<0x11eae8, int(int, int, int, int)> sceMcChdir{}; // at_11eae8
    inline constexpr Function<0x11ebd0, int(int, int)> sceMcFormat{}; // at_11ebd0
    inline constexpr Function<0x11ec60, int(int, int, int)> sceMcDelete{}; // at_11ec60
    inline constexpr Function<0x11ed38, int(int)> sceMcFlush{}; // at_11ed38
    inline constexpr Function<0x11f020, int(int, int)> sceMcUnformat{}; // at_11f020
    inline constexpr Function<0x11f168, int(int)> sceMSIn_Init{}; // sceMSIn_Init
    inline constexpr Function<0x11f290, void(Address, int, int)> sceMSIn_PutMsg{}; // sceMSIn_PutMsg
    inline constexpr Function<0x11f3b8, int(Address, int, Address)> sceMSIn_PutHsMsg{}; // sceMSIn_PutHsMsg
    inline constexpr Function<0x11fae0, int(int, int, Address)> scePadRead{}; // at_11fae0
    inline constexpr Function<0x11fb60, int(int, int)> scePadGetState{}; // at_11fb60
    inline constexpr Function<0x11fd00, int(int, int, int, int)> scePadInfoAct{}; // at_11fd00
    inline constexpr Function<0x11ff40, int(int, int, int, int)> scePadInfoMode{}; // at_11ff40
    inline constexpr Function<0x120078, int(int, int, int, int)> scePadSetMainMode{}; // at_120078
    inline constexpr Function<0x120130, void(int, int, int)> scePadSetActDirect{}; // at_120130
    inline constexpr Function<0x120190, int(int, int, int)> scePadSetActAlign{}; // at_120190
    inline constexpr Function<0x120750, void(int out, int a1)> sceGifPkInit{}; // sceGifPkInit
    inline constexpr Function<0x120760, void(int a0)> sceGifPkReset{}; // sceGifPkReset
    inline constexpr Function<0x120770, int(int a0)> sceGifPkTerminate{}; // sceGifPkTerminate
    inline constexpr Function<0x1207c8, void(int a0, int a1, int a2, int a3)> sceGifPkCnt{}; // sceGifPkCnt
    inline constexpr Function<0x120840, void(int a0, int a1, int a2, int a3, int a4, int a5)> sceGifPkRef{}; // sceGifPkRef
    inline constexpr Function<0x1208d8, void(int a0, int a1, int a2, int a3)> sceGifPkEnd{}; // sceGifPkEnd
    inline constexpr Function<0x120950, Pointer<uint64_t>(int a0, int a1)> sceGifPkReserve{}; // sceGifPkReserve
    inline constexpr Function<0x120968, void(int a0, Quad a1)> sceGifPkOpenGifTag{}; // sceGifPkOpenGifTag
    inline constexpr Function<0x120980, void(int a0)> sceGifPkCloseGifTag{}; // sceGifPkCloseGifTag
    inline constexpr Function<0x120a20, void(int a0, int a1, uint64_t a2)> sceGifPkAddGsAD{}; // sceGifPkAddGsAD
    inline constexpr Function<0x120a48, void(int a0, int fixVramTop, int a2, int a3, int a4, int a5, int a6, int a7, int width, int height)> sceGifPkRefLoadImage{}; // sceGifPkRefLoadImage
    inline constexpr Function<0x120c08, void(int out, int a1)> sceVif1PkInit{}; // sceVif1PkInit
    inline constexpr Function<0x120c18, void(int a0)> sceVif1PkReset{}; // sceVif1PkReset
    inline constexpr Function<0x120c28, int(int vif1Packet)> sceVif1PkTerminate{}; // sceVif1PkTerminate
    inline constexpr Function<0x120c80, void(int vif1Packet, int a1)> sceVif1PkCnt{}; // sceVif1PkCnt
    inline constexpr Function<0x120cd8, void(int vif1Packet, int a1, int a2, int a3, int a4, int a5)> sceVif1PkRef{}; // sceVif1PkRef
    inline constexpr Function<0x120d70, void(int vif1Packet, int a1, int a2)> sceVif1PkCall{}; // sceVif1PkCall
    inline constexpr Function<0x120de0, void(int vif1Packet, int a1)> sceVif1PkEnd{}; // sceVif1PkEnd
    inline constexpr Function<0x120e38, void(int vif1Packet, int a1)> sceVif1PkOpenDirectCode{}; // sceVif1PkOpenDirectCode
    inline constexpr Function<0x120e90, int(int vif1Packet)> sceVif1PkCloseDirectCode{}; // sceVif1PkCloseDirectCode
    inline constexpr Function<0x120ec0, void(int vif1Packet, Quad a1)> sceVif1PkOpenGifTag{}; // sceVif1PkOpenGifTag
    inline constexpr Function<0x120ed8, void(int vif1Packet)> sceVif1PkCloseGifTag{}; // sceVif1PkCloseGifTag
    inline constexpr Function<0x120f78, Pointer<uint64_t>(int vif1Packet, int drawVu)> sceVif1PkReserve{}; // sceVif1PkReserve
    inline constexpr Function<0x120f90, void(int vif1Packet, int a1, int a2)> sceVif1PkAlign{}; // sceVif1PkAlign
    inline constexpr Function<0x121010, void(int a0, int a1)> sceVif1PkAddCode{}; // sceVif1PkAddCode
    inline constexpr Function<0x121028, void(int vif1Packet, int a1, uint64_t tex)> sceVif1PkAddGsAD{}; // sceVif1PkAddGsAD
    inline constexpr Function<0x121058, void(int vif1Packet, int a1, int a2, int a3, int blinkClut, int a5, int a6, int a7, int a8, int a9)> sceVif1PkRefLoadImage{}; // sceVif1PkRefLoadImage
    inline constexpr Function<0x121240, void()> sceSdRemoteInit{}; // sceSdRemoteInit
    inline constexpr Variadic<0x121380, int(int, int, int)> sceSdRemote{}; // sceSdRemote
    inline constexpr Function<0x121588, void(Address, Address, Address)> sceVu0ApplyMatrix{}; // sceVu0ApplyMatrix
    inline constexpr Function<0x1215b8, void(Address, Address, Address)> sceVu0MulMatrix{}; // sceVu0MulMatrix
    inline constexpr Function<0x121600, void(Address, Address, Address)> sceVu0OuterProduct{}; // sceVu0OuterProduct
    inline constexpr Function<0x121620, Float(Address, Address)> sceVu0InnerProduct{}; // sceVu0InnerProduct
    inline constexpr Function<0x121648, void(Address, Address)> sceVu0Normalize{}; // sceVu0Normalize
    inline constexpr Function<0x121680, void(Address, Address)> sceVu0TransposeMatrix{}; // sceVu0TransposeMatrix
    inline constexpr Function<0x1216c8, void(Address, Address)> sceVu0InversMatrix{}; // sceVu0InversMatrix
    inline constexpr Function<0x1217a0, void(Address, Address, Address)> sceVu0AddVector{}; // sceVu0AddVector
    inline constexpr Function<0x1217b8, void(Address, Address, Address)> sceVu0SubVector{}; // sceVu0SubVector
    inline constexpr Function<0x1217e8, void(Address, Address, Float)> sceVu0ScaleVector{}; // sceVu0ScaleVector
    inline constexpr Function<0x121830, void(Address, Address)> sceVu0CopyVector{}; // sceVu0CopyVector
    inline constexpr Function<0x121840, void(Address, Address)> sceVu0CopyMatrix{}; // sceVu0CopyMatrix
    inline constexpr Function<0x1218a8, void(Address)> sceVu0UnitMatrix{}; // sceVu0UnitMatrix
    inline constexpr Function<0x121948, void(Address, Address, Float)> sceVu0RotMatrixZ{}; // sceVu0RotMatrixZ
    inline constexpr Function<0x1219f0, void(Address, Address, Float)> sceVu0RotMatrixX{}; // sceVu0RotMatrixX
    inline constexpr Function<0x121a98, void(Address, Address, Float)> sceVu0RotMatrixY{}; // sceVu0RotMatrixY
    inline constexpr Function<0x121bb8, void(Address, Address, Address, Address)> sceVu0CameraMatrix{}; // sceVu0CameraMatrix
    inline constexpr Function<0x121c68, void(Address, Address, Address, Address)> sceVu0NormalLightMatrix{}; // sceVu0NormalLightMatrix
    inline constexpr Function<0x121e98, void(Address, Address, int, Float, Float, Float)> sceVu0DropShadowMatrix{}; // sceVu0DropShadowMatrix
    inline constexpr Function<0x1220c8, void(Address, Address)> sceVu0CopyVectorXYZ{}; // sceVu0CopyVectorXYZ
    inline constexpr Function<0x1220e8, void(Address, Address, Address, Float)> sceVu0InterVectorXYZ{}; // sceVu0InterVectorXYZ
    inline constexpr Function<0x122118, void(Address, Address, Float)> sceVu0ScaleVectorXYZ{}; // sceVu0ScaleVectorXYZ
    inline constexpr Function<0x122268, void()> sceVpu0Reset{}; // sceVpu0Reset
    inline constexpr Function<0x1222d0, int(Address, int, int, int, int)> game_construct_array{}; // __construct_array
    inline constexpr Function<0x122400, int(int, int, int, int, int)> game_construct_new_array{}; // __construct_new_array
    inline constexpr Function<0x122550, void(Address)> operator_delete{}; // __dl__FPv
    inline constexpr Function<0x122930, int(int, int, int)> game_register_global_object{}; // __register_global_object
    inline constexpr Function<0x122da0, void()> mwInit{}; // mwInit
    inline constexpr Function<0x122f40, void(int, int)> mwLoadOverlay{}; // mwLoadOverlay
    inline constexpr Function<0x122fb0, void(Address, Address, Address)> VectorMax{}; // VectorMax__FPfPfPf
    inline constexpr Function<0x122fd0, void(Address, Address, Address, Address)> VectorMax2{}; // VectorMax__FPfPfPfPf
    inline constexpr Function<0x122ff0, void(Address, Address, Address, Address, Address)> VectorMax3{}; // VectorMax__FPfPfPfPfPf
    inline constexpr Function<0x123020, void(Address, Address, Address)> VectorMin{}; // VectorMin__FPfPfPf
    inline constexpr Function<0x123040, void(Address, Address, Address, Address, Address)> VectorMin2{}; // VectorMin__FPfPfPfPfPf
    inline constexpr Function<0x123070, void(Address, Address, Address, Address)> VectorMaxMin{}; // VectorMaxMin__FPfPfPfPf
    inline constexpr Function<0x123090, void(Address, Address, Address, Address, Address)> VectorMaxMin2{}; // VectorMaxMin__FPfPfPfPfPf
    inline constexpr Function<0x1230c0, void(Address, Address, Address, Address, Address, Address)> VectorMaxMin3{}; // VectorMaxMin__FPfPfPfPfPfPf
    inline constexpr Function<0x123100, void(Address, Address, Address, Address)> PlaneNormal{}; // PlaneNormal__FPfPfPfPf
    inline constexpr Function<0x123130, Float(Address, Address, Address)> DistPlanePoint{}; // DistPlanePoint__FPfPfPf
    inline constexpr Function<0x123180, int(Address direction, Address hitPoint, Address origin, Address delta)> ReflectionPlane{}; // ReflectionPlane__FPfPfPfPf
    inline constexpr Function<0x123230, int(Address p, Address q, Address a, Address b, Address c, Address normal, Address out)> IntersectionPoint_line_poly3{}; // IntersectionPoint_line_poly3__FPfPfPfPfPfPfPf
    inline constexpr Function<0x123380, int(Address p, Address a, Address b, Address c, Address normal)> Check_Point_Poly3_XYZ{}; // Check_Point_Poly3_XYZ__FPfPfPfPfPf
    inline constexpr Function<0x123560, Float(Address)> DistVector{}; // DistVector__FPf
    inline constexpr Function<0x123590, Float(Address, Address)> DistVector2{}; // DistVector__FPfPf
    inline constexpr Function<0x1235d0, void(Address, Address, Address)> MulMatrix{}; // MulMatrix__FPA4_fPA4_fPA4_f
    inline constexpr Function<0x123650, void(Address m, Float angle)> RotMatrixY{}; // RotMatrixY__FPA4_ff
    inline constexpr Function<0x1236d0, void(Address matrix, Address delta)> LookAtMatrixZ{}; // LookAtMatrixZ__FPA4_fPf
    inline constexpr Function<0x1237e0, void(Address, Address, Address, int)> ApplyMatrixN{}; // ApplyMatrixN__FPA4_fPA4_fPA4_fi
    inline constexpr Function<0x123840, void(Address, Address, Address, Float, int)> VectorInterpolate{}; // VectorInterpolate__FPfPfPffi
    inline constexpr Function<0x1239d0, Float(Float, Float, Float, int)> AngleInterpolate{}; // AngleInterpolate__Ffffi
    inline constexpr Function<0x123b30, int(Float x, Float y, Float tolerance)> AngleCmp{}; // AngleCmp__Ffff
    inline constexpr Function<0x123be0, Float(Float stackFloat)> AngleLimit{}; // AngleLimit__Ff
    inline constexpr Function<0x123cb0, Float()> rnd{}; // rnd__Fv
    inline constexpr Function<0x123cf0, Float()> nrnd{}; // nrnd__Fv
    inline constexpr Function<0x123db0, void()> CreateSinTable{}; // CreateSinTable__Fv
    inline constexpr Function<0x123e40, Float(Float angle)> Sinf{}; // Sinf__Ff
    inline constexpr Function<0x123f00, Float(Float angle)> Cosf{}; // Cosf__Ff
    inline constexpr Function<0x123f30, void(Address self, int steps)> CCamera_Step{}; // Step__7CCameraFi
    inline constexpr Function<0x124210, void(Address self)> CCamera_Stay{}; // Stay__7CCameraFv
    inline constexpr Function<0x124260, void(Address self, Address Address, Float x, Float y, Float z)> CCamera_SetPos2{}; // SetPos__7CCameraFP6CFramefff
    inline constexpr Function<0x124290, void(Address self, Address xyz)> CCamera_SetPos{}; // SetPos__7CCameraFPf
    inline constexpr Function<0x1242d0, void(Address self, Address frame, Float x, Float y, Float z)> CCamera_SetNextPos{}; // SetNextPos__7CCameraFP6CFramefff
    inline constexpr Function<0x1242f0, void(Address self, Address frame, Float nextRefX, Float nextRefY, Float nextRefZ)> CCamera_SetRef3{}; // SetRef__7CCameraFP6CFramefff
    inline constexpr Function<0x124310, Pointer<FVector>(Address self, Address vector)> CCamera_SetRef{}; // SetRef__7CCameraFPf
    inline constexpr Function<0x124350, void(Address self, Float nextRefX, Float nextRefY, Float nextRefZ)> CCamera_SetRef2{}; // SetRef__7CCameraFfff
    inline constexpr Function<0x124380, void(Address self, Address frame, Float x, Float y, Float z)> CCamera_SetNextRef{}; // SetNextRef__7CCameraFP6CFramefff
    inline constexpr Function<0x1243a0, void(Address self, Address dir)> CCamera_GetDir{}; // GetDir__7CCameraFPf
    inline constexpr Function<0x1243e0, void(Address self, Address matrix)> CCamera_GetCameraMatrix{}; // GetCameraMatrix__7CCameraFPA4_f
    inline constexpr Function<0x124650, void(Address self, Float speed2)> CCamera_SetSpeed{}; // SetSpeed__7CCameraFf
    inline constexpr Function<0x124660, void(Address self, Float roll)> CCamera_SetRoll{}; // SetRoll__7CCameraFf
    inline constexpr Function<0x124670, void(Address self, Address pos)> CCamera_GetPos{}; // GetPos__7CCameraFPf
    inline constexpr Function<0x1246a0, void(Address self, Address out)> CCamera_GetRef{}; // GetRef__7CCameraFPf
    inline constexpr Function<0x1246d0, Float(Address self)> CCamera_GetAngleH{}; // GetAngleH__7CCameraFv
    inline constexpr Function<0x1246e0, Float(Address self)> CCamera_GetRoll{}; // GetRoll__7CCameraFv
    inline constexpr Function<0x1246f0, Pointer<CCamera>(Address self, Float speed2)> CCamera_construct{}; // __ct__7CCameraFf
    inline constexpr Function<0x124770, Pointer<CCamera>(Address self, int deleting)> CCamera_destroy{}; // __dt__7CCameraFv
    inline constexpr Function<0x1247d0, void(Address self, int steps)> CCameraFollow_Step{}; // Step__13CCameraFollowFi
    inline constexpr Function<0x124a50, void(Address self)> CCameraFollow_Stay{}; // Stay__13CCameraFollowFv
    inline constexpr Function<0x124aa0, void(Address self, Address cameraFollow)> CCameraFollow_assign{}; // __as__13CCameraFollowFRC13CCameraFollow
    inline constexpr Function<0x124ae0, void(Address self, Float followX, Float followY, Float followZ)> CCameraFollow_SetFollow{}; // SetFollow__13CCameraFollowFfff
    inline constexpr Function<0x124b00, void(Address self)> CCameraFollow_FollowOn{}; // FollowOn__13CCameraFollowFv
    inline constexpr Function<0x124b10, void(Address self)> CCameraFollow_FollowOff{}; // FollowOff__13CCameraFollowFv
    inline constexpr Function<0x124b20, void(Address self, Float angleTarget)> CCameraFollow_SetAngle{}; // SetAngle__13CCameraFollowFf
    inline constexpr Function<0x124b30, void(Address self, Float angle2)> CCameraFollow_SetAngleSoon{}; // SetAngleSoon__13CCameraFollowFf
    inline constexpr Function<0x124b40, Float(Address self)> CCameraFollow_GetAngle{}; // GetAngle__13CCameraFollowFv
    inline constexpr Function<0x124b50, void(Address self, Float height)> CCameraFollow_AddAngle{}; // AddAngle__13CCameraFollowFf
    inline constexpr Function<0x124b70, void(Address self, Float distance)> CCameraFollow_SetDistance{}; // SetDistance__13CCameraFollowFf
    inline constexpr Function<0x124b80, Float(Address self)> CCameraFollow_GetDistance{}; // GetDistance__13CCameraFollowFv
    inline constexpr Function<0x124b90, void(Address self, Float height)> CCameraFollow_AddDistance{}; // AddDistance__13CCameraFollowFf
    inline constexpr Function<0x124bb0, void(Address self, Float height)> CCameraFollow_SetHeight{}; // SetHeight__13CCameraFollowFf
    inline constexpr Function<0x124bc0, Float(Address self)> CCameraFollow_GetHeight{}; // GetHeight__13CCameraFollowFv
    inline constexpr Function<0x124bd0, void(Address self, Float height)> CCameraFollow_AddHeight{}; // AddHeight__13CCameraFollowFf
    inline constexpr Function<0x124bf0, Pointer<CCameraFollow>(Address self, Float distance, Float height, Float angle2, Float speed2)> CCameraFollow_construct{}; // __ct__13CCameraFollowFffff
    inline constexpr Function<0x124c80, Pointer<CCameraFollow>(Address self, int deleting)> CCameraFollow_destroy{}; // __dt__13CCameraFollowFv
    inline constexpr Function<0x124cf0, void(Address maxCorner, Address minCorner, Address vertexA, Address vertexB, Address vertexC)> vu_maxmin3{}; // vu_maxmin3__FPfPfPfPfPf
    inline constexpr Function<0x124d20, void(Address normal, Address vertices, Address vertexB, Address vertexC)> vu_normal{}; // vu_normal__FPfPfPfPf
    inline constexpr Function<0x124d50, void(Address self)> CCollision_CreateBBox{}; // CreateBBox__10CCollisionFv
    inline constexpr Function<0x124eb0, int(Address self, Address unused)> CCollision_GetVertexAddress{}; // GetVertexAddress__10CCollisionFPi
    inline constexpr Function<0x124ec0, int(Address self, int polygonNo, Address unused, Address unused2, Address unused3)> CCollisionMDT_GetPolygon{}; // GetPolygon__13CCollisionMDTFiPA4_fPA4_fPA4_f
    inline constexpr Function<0x124f10, int(Address self, Address vector)> CCollisionMDT_GetMaxY{}; // GetMaxY__13CCollisionMDTFPf
    inline constexpr Function<0x125120, int(Address self, Address vector, Address q, Address hitPos)> CCollisionMDT_Intersection{}; // Intersection__13CCollisionMDTFPfPfPf
    inline constexpr Function<0x1254f0, int(Address self, Address vertexCount)> CCollisionMDT_GetVertexAddress{}; // GetVertexAddress__13CCollisionMDTFPi
    inline constexpr Function<0x125540, int(Address self, Address poly, Address center, Float radius)> CCollisionMDT_PickUpNearPoly3{}; // PickUpNearPoly__13CCollisionMDTFP6CCPolyPff
    inline constexpr Function<0x1256c0, int(Address self, Address out, Address boxCorners)> CCollisionMDT_PickUpNearPoly2{}; // PickUpNearPoly__13CCollisionMDTFP6CCPolyRC7CBoxVu0
    inline constexpr Function<0x1258b0, int(Address self, Address poly)> CCollisionMDT_PickUpNearPoly{}; // PickUpNearPoly__13CCollisionMDTFP6CCPoly
    inline constexpr Function<0x125970, void(Address self)> CCollisionMDT_Initialize{}; // Initialize__13CCollisionMDTFv
    inline constexpr Function<0x125990, void()> InitializeDataBuffer{}; // InitializeDataBuffer__Fv
    inline constexpr Function<0x125a90, int(Address dataAlloc2, int size)> SetDataBuffer{}; // SetDataBuffer__FP14CDataAlloc2<1>i
    inline constexpr Function<0x125ae0, void(int unused, int size)> SetPacketReadBuffer{}; // SetPacketReadBuffer__Fii
    inline constexpr Function<0x125bc0, void()> BufferAllClear{}; // BufferAllClear__Fv
    inline constexpr Function<0x125e20, int(Address letter)> htoi{}; // htoi__FPc
    inline constexpr Function<0x125ef0, void(Address frame2, int attr)> SetFrameAttr{}; // SetFrameAttr__FP6CFramei
    inline constexpr Function<0x1262b0, Pointer<CFrameVu1>(Address file, Address alloc, int attr, Address shadowed, Address lit)> LoadMDSFile2{}; // LoadMDSFile__FPUiP14CDataAlloc2<1>iPPcPPc
    inline constexpr Function<0x126770, Pointer<CVisualVu1>(Address model, Address alloc, int attr)> CreateVisual{}; // CreateVisual__FPUiP14CDataAlloc2<1>i
    inline constexpr Function<0x126b30, void(Address mdtHeader)> ArrangeShadowMDT{}; // ArrangeShadowMDT__FPUi
    inline constexpr Function<0x126eb0, void(Address out, Address fileNames, Address alloc, int attr)> LoadMDSFileLOD{}; // LoadMDSFileLOD__FPP9CFrameVu1PPUiP14CDataAlloc2<1>i
    inline constexpr Function<0x126f70, int(Address mdsHeader, Address dataAlloc)> LoadCollisionFile2{}; // LoadCollisionFile__FPUiP14CDataAlloc2<1>
    inline constexpr Function<0x127250, Pointer<CCollisionMDT>(Address mdtHeader, Address dataAlloc2)> CreateCollisionMDT{}; // CreateCollisionMDT__FPUiP14CDataAlloc2<1>
    inline constexpr Function<0x1274a0, Pointer<CFrameVu1>(Address file, int attr, int unused)> LoadMDSFile{}; // LoadMDSFile__FPUiii
    inline constexpr Function<0x1274e0, void(Address box3, Address matrix, int vertexCount)> CreateBBox{}; // CreateBBox__FP8CBox3<f>PA4_fi
    inline constexpr Function<0x127610, Pointer<CFrame>(Address frame2, Address dataAlloc)> CopyFrameVu1{}; // CopyFrameVu1__FP9CFrameVu1P14CDataAlloc2<1>
    inline constexpr Function<0x127700, Pointer<CFrame>(Address frame2, Address dataAlloc)> CopyFrame{}; // CopyFrame__FP6CFrameP14CDataAlloc2<1>
    inline constexpr Function<0x1277f0, void(Address values, Address unused, Address readBuffer, int unused2)> LoadLODData{}; // LoadLODData__FPP9CFrameVu1PPcPUii
    inline constexpr Function<0x127800, int(Address mdsHeader)> LoadCollisionFile{}; // LoadCollisionFile__FPUi
    inline constexpr Function<0x127830, int(Address self, int unused, Address unused2, Address unused3, Address unused4)> CCollision_GetPolygon{}; // GetPolygon__10CCollisionFiPA4_fPA4_fPA4_f
    inline constexpr Function<0x127840, int(Address self, Address unused)> CCollision_GetMaxY{}; // GetMaxY__10CCollisionFPf
    inline constexpr Function<0x127850, int(Address self, Address unused, Address unused2, Address unused3)> CCollision_Intersection{}; // Intersection__10CCollisionFPfPfPf
    inline constexpr Function<0x127860, int(Address self, Address polys)> CCollision_PickUpNearPoly{}; // PickUpNearPoly__10CCollisionFP6CCPoly
    inline constexpr Function<0x127870, int(Address self, Address polys, Address box)> CCollision_PickUpNearPoly2{}; // PickUpNearPoly__10CCollisionFP6CCPolyRC7CBoxVu0
    inline constexpr Function<0x127880, int(Address self, Address polys, Address unused, Float unused2)> CCollision_PickUpNearPoly3{}; // PickUpNearPoly__10CCollisionFP6CCPolyPff
    inline constexpr Function<0x127890, void(Address self)> CCollision_Initialize{}; // Initialize__10CCollisionFv
    inline constexpr Function<0x1278a0, int(Address self, int size)> CDataAlloc2_1_Alloc{}; // Alloc__14CDataAlloc2<1>Fi
    inline constexpr Function<0x127900, Pointer<MdtHeader>(Address self, int size)> CDataAlloc2_1_Alloc64{}; // Alloc64__14CDataAlloc2<1>Fi
    inline constexpr Function<0x127980, void(Address self)> CDataAlloc2_1_Align64{}; // Align64__14CDataAlloc2<1>Fv
    inline constexpr Function<0x127a00, int(Address self, int size)> CDataAlloc_1_1690000_Alloc64{}; // Alloc64__21CDataAlloc<1,1690000>Fi
    inline constexpr Function<0x127aa0, void(Address self)> CDataAlloc_1_1690000_Align64{}; // Align64__21CDataAlloc<1,1690000>Fv
    inline constexpr Function<0x127b40, Pointer<CDataAlloc2>(Address self, int size)> CDataAlloc2_1_construct2{}; // __ct__14CDataAlloc2<1>Fi
    inline constexpr Function<0x127b80, int(int unused, Address n1_Alloc)> operator_new{}; // __nw__FUiP1
    inline constexpr Function<0x127b90, int(int unused, Address n1_Alloc)> operator_new_array{}; // __nwa__FUiP1
    inline constexpr Function<0x127ba0, void()> DevInit{}; // DevInit__Fv
    inline constexpr Function<0x127bf0, void(Address q, Address m)> QuatToMat{}; // QuatToMat__FPfPA4_f
    inline constexpr Function<0x127cc0, void(Address self)> CFrameAttr_Initialize{}; // Initialize__10CFrameAttrFv
    inline constexpr Function<0x127d40, int(Address self)> CFrameAttr_construct{}; // __ct__10CFrameAttrFv
    inline constexpr Function<0x127d70, int(Address self)> CFrame_Initialize{}; // Initialize__6CFrameFv
    inline constexpr Function<0x127e80, void(Address self, Float x, Float y, Float z)> CFrame_SetPosition2{}; // SetPosition__6CFrameFfff
    inline constexpr Function<0x127ee0, void(Address self, Address xyz)> CFrame_SetPosition{}; // SetPosition__6CFrameFPf
    inline constexpr Function<0x127f50, void(Address self, Float x, Float y, Float z)> CFrame_SetScale2{}; // SetScale__6CFrameFfff
    inline constexpr Function<0x127fb0, void(Address self, Address xyz)> CFrame_SetScale{}; // SetScale__6CFrameFPf
    inline constexpr Function<0x128020, int(Address self)> CFrame_GetFrameNum{}; // GetFrameNum__6CFrameFv
    inline constexpr Function<0x128080, void(Address self, Address parent)> CFrame_SetParent{}; // SetParent__6CFrameFP6CFrame
    inline constexpr Function<0x1280d0, void(Address self, Address brother)> CFrame_SetBrother{}; // SetBrother__6CFrameFP6CFrame
    inline constexpr Function<0x128120, void(Address self, Address child)> CFrame_SetChild{}; // SetChild__6CFrameFP6CFrame
    inline constexpr Function<0x128180, void(Address self, Address parent)> CFrame_SetReference{}; // SetReference__6CFrameFP6CFrame
    inline constexpr Function<0x1281a0, void(Address self)> CFrame_DeleteReference{}; // DeleteReference__6CFrameFv
    inline constexpr Function<0x1281b0, int(Address self, Address matrix)> CFrame_GetLWMatrix{}; // GetLWMatrix__6CFrameFPA4_f
    inline constexpr Function<0x128510, int(Address self)> CFrame_GetInverseMatrix{}; // GetInverseMatrix__6CFrameFv
    inline constexpr Function<0x128560, void(Address self, Address matrix)> CFrame_SetTransMatrix{}; // SetTransMatrix__6CFrameFPA4_f
    inline constexpr Function<0x1285a0, void(Address self, Address quaternion)> CFrame_SetTransMatrix2{}; // SetTransMatrix__6CFrameFPf
    inline constexpr Function<0x1285f0, int(Address nameA, Address nameB)> StrCmp{}; // StrCmp__FPcPc
    inline constexpr Function<0x1286e0, int(Address nameA, Address nameB)> FrameNameComp{}; // FrameNameComp__FPcPc
    inline constexpr Function<0x128700, Pointer<CFrame>(Address self, Address name)> CFrame_SearchFrame{}; // SearchFrame__6CFrameFPc
    inline constexpr Function<0x128790, void(Address self, Address box, int children)> CFrame_GetBoundBox{}; // GetBoundBox__6CFrameFP7CBoxVu0i
    inline constexpr Function<0x128920, void(Address self, Address vector)> CFrame_ScaleBoundBox{}; // ScaleBoundBox__6CFrameFPf
    inline constexpr Function<0x128b50, void(Address self, Address frameAttributes, int children, int mode)> CFrame_SetAttr{}; // SetAttr__6CFrameFR10CFrameAttrii
    inline constexpr Function<0x128d60, void(Address self, Address out, Address local)> CFrame_GetWorldPosition{}; // GetWorldPosition__6CFrameFPfPf
    inline constexpr Function<0x128dc0, void(Address self, Float x, Float y, Float z)> CFrame_SetRotation{}; // SetRotation__6CFrameFfff
    inline constexpr Function<0x128e30, void(Address self, Address out)> CFrame_GetRotation{}; // GetRotation__6CFrameFPf
    inline constexpr Function<0x128e80, void(Address self, int type)> CFrame_SetRotType{}; // SetRotType__6CFrameFi
    inline constexpr Function<0x128eb0, void(Address self, Address frame2)> CFrame_assign{}; // __as__6CFrameFR6CFrame
    inline constexpr Function<0x128f00, void(Address matrix, Address matrix2, Address shadowPoint, Address shadowNormal)> ShadowMatrix{}; // ShadowMatrix__FPA4_fPA4_fPfPf
    inline constexpr Function<0x129130, void(Address matrix, Address matrix2, Address matrix3, Address mgRenderInfo2)> ShadowClipBox{}; // ShadowClipBox__FPA4_fPA4_fPA4_fP10RenderInfo
    inline constexpr Function<0x129360, int(Address packet, Address alpha, Address testReg, Address zbuf)> SetGsReg3{}; // SetGsReg3__FPUiPUlPUlPUl
    inline constexpr Function<0x129400, int(Address self, Address out, Address mgRenderInfo2)> CFrameVu1_DrawVu1{}; // DrawVu1__9CFrameVu1FPUiP10RenderInfo
    inline constexpr Function<0x12a110, int(Address self, Address vif1Packet, Address renderInfo)> CFrameVu1_DrawVu12{}; // DrawVu1__9CFrameVu1FP13sceVif1PacketP10RenderInfo
    inline constexpr Function<0x12a190, void(Address self, Address collision)> CFrame_SetCollision{}; // SetCollision__6CFrameFP10CCollision
    inline constexpr Function<0x12a1a0, int(Address self, Address unused, Address unused2)> CFrame_DrawVu1{}; // DrawVu1__6CFrameFPUiP10RenderInfo
    inline constexpr Function<0x12a1b0, int(Address self, Address packet, Address unused)> CFrame_DrawVu12{}; // DrawVu1__6CFrameFP13sceVif1PacketP10RenderInfo
    inline constexpr Function<0x12a1c0, Pointer<CFrame>(Address self)> CFrame_construct{}; // __ct__6CFrameFv
    inline constexpr Function<0x12a210, void(Address self, Address visual)> CFrameVu1_SetVisual{}; // SetVisual__9CFrameVu1FP10CVisualVu1
    inline constexpr Function<0x12a220, Pointer<CVisualVu1>(Address self)> CFrameVu1_GetVisual{}; // GetVisual__9CFrameVu1Fv
    inline constexpr Function<0x12a230, void(Address self)> CFrameVu1_Initialize{}; // Initialize__9CFrameVu1Fv
    inline constexpr Function<0x12a260, Pointer<CFrameVu1>(Address self)> CFrameVu1_construct{}; // __ct__9CFrameVu1Fv
    inline constexpr Function<0x12a2b0, void(Address self, Address frame2)> CFrameVu1_assign{}; // __as__9CFrameVu1FR9CFrameVu1
    inline constexpr Function<0x12a300, void(Address)> pre_trance_normal{}; // pre_trance_normal__FPA4_f
    inline constexpr Function<0x12a320, void(Address, Address, Address, Address)> trance_normal{}; // trance_normal__FPfPfPfPf
    inline constexpr Function<0x12a390, int(Address self, Address polys, Address boxCorners)> CFrame_PickUpNearPoly{}; // PickUpNearPoly__6CFrameFP6CCPolyRC7CBoxVu0
    inline constexpr Function<0x12a610, void(Address self)> CGamePad_Init{}; // Init__8CGamePadFv
    inline constexpr Function<0x12a830, int(Address status, int port, int slot)> pad_button_read{}; // pad_button_read__FP10PAD_STATUSii
    inline constexpr Function<0x12a900, void(Address status, int port, int slot)> read_pad{}; // read_pad__FP10PAD_STATUSii
    inline constexpr Function<0x12ad70, void(Address self)> CGamePad_UpDate{}; // UpDate__8CGamePadFv
    inline constexpr Function<0x12b140, void(Address self)> CGamePad_Step{}; // Step__8CGamePadFv
    inline constexpr Function<0x12b230, int(int stick)> AxisCalibration{}; // AxisCalibration__Fi
    inline constexpr Function<0x12b2b0, int(Address self)> CGamePad_GetRX{}; // GetRX__8CGamePadFv
    inline constexpr Function<0x12b2e0, int(Address self)> CGamePad_GetRY{}; // GetRY__8CGamePadFv
    inline constexpr Function<0x12b310, int(Address self)> CGamePad_GetLX{}; // GetLX__8CGamePadFv
    inline constexpr Function<0x12b340, int(Address self)> CGamePad_GetLY{}; // GetLY__8CGamePadFv
    inline constexpr Function<0x12b370, int(Address self)> CGamePad_GetRX2{}; // GetRX2__8CGamePadFv
    inline constexpr Function<0x12b3a0, int(Address self)> CGamePad_GetRY2{}; // GetRY2__8CGamePadFv
    inline constexpr Function<0x12b3d0, int(Address self)> CGamePad_GetLX2{}; // GetLX2__8CGamePadFv
    inline constexpr Function<0x12b400, int(Address self)> CGamePad_GetLY2{}; // GetLY2__8CGamePadFv
    inline constexpr Function<0x12b430, int(Address self)> CGamePad_AllOn{}; // AllOn__8CGamePadFv
    inline constexpr Function<0x12b4f0, void(Address self, int buttons)> CGamePad_CancelAutoRepeat{}; // CancelAutoRepeat__8CGamePadFi
    inline constexpr Function<0x12b560, void(Address self, int buttons, int delays, int intervals)> CGamePad_SetAutoRepeat{}; // SetAutoRepeat__8CGamePadFiii
    inline constexpr Function<0x12b5e0, void(Address self, int keyLock)> CGamePad_KeyLock{}; // KeyLock__8CGamePadFi
    inline constexpr Function<0x12b5f0, void(Address self, int keyLock2)> CGamePad_KeyLock2{}; // KeyLock2__8CGamePadFi
    inline constexpr Function<0x12b600, int(Address self)> CGamePad_GetPadOn{}; // GetPadOn__8CGamePadFv
    inline constexpr Function<0x12b630, int(Address self)> CGamePad_GetPadDown{}; // GetPadDown__8CGamePadFv
    inline constexpr Function<0x12b660, int(Address self)> CGamePad_GetPadUp{}; // GetPadUp__8CGamePadFv
    inline constexpr Function<0x12b690, Float(Address self)> CGamePad_GetRXf{}; // GetRXf__8CGamePadFv
    inline constexpr Function<0x12b6d0, Float(Address self)> CGamePad_GetRYf{}; // GetRYf__8CGamePadFv
    inline constexpr Function<0x12b710, Float(Address self)> CGamePad_GetLXf{}; // GetLXf__8CGamePadFv
    inline constexpr Function<0x12b750, Float(Address self)> CGamePad_GetLYf{}; // GetLYf__8CGamePadFv
    inline constexpr Function<0x12b790, Float(Address self)> CGamePad_GetLXf2{}; // GetLXf2__8CGamePadFv
    inline constexpr Function<0x12b7d0, Float(Address self)> CGamePad_GetLYf2{}; // GetLYf2__8CGamePadFv
    inline constexpr Function<0x12b810, int(Address self, int buttons)> CGamePad_On{}; // On__8CGamePadFi
    inline constexpr Function<0x12b840, int(Address self, int buttons)> CGamePad_On2{}; // On2__8CGamePadFi
    inline constexpr Function<0x12b870, int(Address self, int buttons)> CGamePad_Down{}; // Down__8CGamePadFi
    inline constexpr Function<0x12b8b0, int(Address self, int buttons)> CGamePad_Down2{}; // Down2__8CGamePadFi
    inline constexpr Function<0x12b8f0, void(Address self)> CGamePad_AutoRepeatOff{}; // AutoRepeatOff__8CGamePadFv
    inline constexpr Function<0x12b920, void(Address self, int menuMode)> CGamePad_MenuModeOn{}; // MenuModeOn__8CGamePadFi
    inline constexpr Function<0x12b930, void(Address self)> CGamePad_MenuModeOff{}; // MenuModeOff__8CGamePadFv
    inline constexpr Function<0x12b940, void(Address self, int motor, int motors, int motorTimers)> CGamePad_SetVibration{}; // SetVibration__8CGamePadFiii
    inline constexpr Function<0x12b9b0, void(Address self, int vibration)> CGamePad_VibrationEnable{}; // VibrationEnable__8CGamePadFi
    inline constexpr Function<0x12b9c0, void(Address self)> CGamePad_StopVibration{}; // StopVibration__8CGamePadFv
    inline constexpr Function<0x12ba20, void(Address self)> CSpriteTable_DrawTable{}; // DrawTable__12CSpriteTableFv
    inline constexpr Function<0x12be90, void(Address self, int x, int y, Address mgSprite, int tail, int alignment)> CSpriteTable_AddTable{}; // AddTable__12CSpriteTableFiiP9MG_SPRITEii
    inline constexpr Function<0x12bff0, void(Address self, int x, int y, Address gsTex0Reg, Address screenRect, int tail, int alignment)> CSpriteTable_AddTable2{}; // AddTable__12CSpriteTableFiiP9sceGsTex0P4RECTii
    inline constexpr Function<0x12c060, void(Address self, Address entries, int entryCount, int count2)> CSpriteTable_Initialize{}; // Initialize__12CSpriteTableFP12SPRITE_TABLEii
    inline constexpr Function<0x12c0c0, int(Address self)> CSpriteTable_GetNext{}; // GetNext__12CSpriteTableFv
    inline constexpr Function<0x12c0f0, void(Address self)> CSpriteTable_ClearPointer{}; // ClearPointer__12CSpriteTableFv
    inline constexpr Function<0x12c170, int(int cause)> VSyncCallBack{}; // VSyncCallBack__Fi
    inline constexpr Function<0x12c210, int()> MGGetVSyncCount{}; // MGGetVSyncCount__Fv
    inline constexpr Function<0x12c220, void()> MGInit{}; // MGInit__Fv
    inline constexpr Function<0x12c700, void(Address vsyncCallback)> MGInitVSyncCallBack{}; // MGInitVSyncCallBack__FPFi_i
    inline constexpr Function<0x12c720, void(Address bufferA, Address bufferB)> MGInitVif1Packet{}; // MGInitVif1Packet__FP1P1
    inline constexpr Function<0x12c800, void()> StoreImage{}; // StoreImage__Fv
    inline constexpr Function<0x12cd90, void()> MGBeginFrame{}; // MGBeginFrame__Fv
    inline constexpr Function<0x12d070, void(int count)> WaitVSync{}; // WaitVSync__Fi
    inline constexpr Function<0x12d100, void()> MGEndFrame{}; // MGEndFrame__Fv
    inline constexpr Function<0x12d6d0, void(int mgWaitVSync2)> MGFlipWaitVSync{}; // MGFlipWaitVSync__Fi
    inline constexpr Function<0x12d6e0, int(Float projScaleX, Float nearDist, Float farDist)> MGSetRenderInfo{}; // MGSetRenderInfo__Ffff
    inline constexpr Function<0x12d960, int(Float projScaleX)> MGSetProjection{}; // MGSetProjection__Ff
    inline constexpr Function<0x12d990, Float()> MGGetProjection{}; // MGGetProjection__Fv
    inline constexpr Function<0x12d9a0, void()> MGSetWindowRect{}; // MGSetWindowRect__Fv
    inline constexpr Function<0x12dae0, void(Address intRect)> MGSetWindowRect2{}; // MGSetWindowRect__F8CRect<i>
    inline constexpr Function<0x12dc20, void(Address light2, Address color2)> MGSetPLight{}; // MGSetPLight__FPA4_fPA4_f
    inline constexpr Function<0x12dcb0, void(Address light2, Address color2)> MGGetPLight{}; // MGGetPLight__FPA4_fPA4_f
    inline constexpr Function<0x12dd00, void(Address color2)> MGSetAmbient{}; // MGSetAmbient__FPf
    inline constexpr Function<0x12dd30, void(Address color2)> MGGetAmbient{}; // MGGetAmbient__FPf
    inline constexpr Function<0x12dd60, void(Address matrix, Float m00, Float m11)> MGSetViewMatrix_sub{}; // MGSetViewMatrix_sub__FPA4_fff
    inline constexpr Function<0x12df70, void(Address matrix)> MGSetViewMatrix{}; // MGSetViewMatrix__FPA4_f
    inline constexpr Function<0x12dfa0, void(Address matrix, Address vector)> MGSetViewMatrix2{}; // MGSetViewMatrix__FPA4_fPf
    inline constexpr Function<0x12e010, void(Float fogNear, Float fogFar, int fogR, int fogG, int fogB, Float fogMin, Float fogMax)> MGSetFogParm{}; // MGSetFogParm__FffUcUcUcff
    inline constexpr Function<0x12e090, void(Float red, Float green, Float blue, Float alpha)> MGSetBGColor2{}; // MGSetBGColor__Fffff
    inline constexpr Function<0x12e210, void(Address vector)> MGSetBGColor{}; // MGSetBGColor__FPf
    inline constexpr Function<0x12e240, void(Address color)> MGGetBGColor{}; // MGGetBGColor__FPf
    inline constexpr Function<0x12e270, void(int scissorForce)> MGScisioringForce{}; // MGScisioringForce__Fi
    inline constexpr Function<0x12e280, int()> GetVif1Packet{}; // GetVif1Packet__Fv
    inline constexpr Function<0x12e290, int(Address out, Address point, int clipped)> MGRotTransPers{}; // MGRotTransPers__FPiPfi
    inline constexpr Function<0x12e4e0, int(Address out, Address point, int clipped)> MGRotTransPers2D{}; // MGRotTransPers2D__FPiPfi
    inline constexpr Function<0x12e740, int(Address outMin, Address outMax, Address pos, Float w, Float h, int unclipped)> MGRotTransPers3DSprite{}; // MGRotTransPers3DSprite__FPiPiPfffi
    inline constexpr Function<0x12e990, void(Address out, Address normal)> MGCalcColor{}; // MGCalcColor__FPfPf
    inline constexpr Function<0x12ea40, int(Address point)> MGClipVertex{}; // MGClipVertex__FPf
    inline constexpr Function<0x12ec80, int(Address r4)> MGClipBox{}; // MGClipBox__FP7CBoxVu0
    inline constexpr Function<0x12ed80, void(Address frame2)> MGDraw{}; // MGDraw__FP6CFrame
    inline constexpr Function<0x12edf0, void(Address gsTestReg)> MGSetGsTEST{}; // MGSetGsTEST__FP9sceGsTest
    inline constexpr Function<0x12eec0, int(Address gsZbufReg)> MGSetGsZBUF{}; // MGSetGsZBUF__FP9sceGsZbuf
    inline constexpr Function<0x12ef90, void(Address gsAlphaReg)> MGSetGsALPHA{}; // MGSetGsALPHA__FP10sceGsAlpha
    inline constexpr Function<0x12f060, void(Address gsTexaReg)> MGSetGsTEXA{}; // MGSetGsTEXA__FP9sceGsTexa
    inline constexpr Function<0x12f130, void(Address gsTex0Reg)> MGGetFBuffTex{}; // MGGetFBuffTex__FP9sceGsTex0
    inline constexpr Function<0x12f1a0, void(Address gsTex0Reg)> MGGetFBuffBackTex{}; // MGGetFBuffBackTex__FP9sceGsTex0
    inline constexpr Function<0x12f210, void(Address gsTex0Reg, Address intRect, Address gsTex0Reg2, int dstX, int dstY, int pixelOrder)> MGMoveImage{}; // MGMoveImage__FP9sceGsTex0RC8CRect<i>P9sceGsTex0iii
    inline constexpr Function<0x12f430, void(Address gsTex0Reg, Address intRect, Address gsTex0Reg2, Address intRect2)> MGStretchMoveImage{}; // MGStretchMoveImage__FP9sceGsTex0RC8CRect<i>P9sceGsTex0RC8CRect<i>
    inline constexpr Function<0x12f970, void(Address gsTex0Reg, int unused, int unused2, int unused3)> MGMoveFrameBuffImage{}; // MGMoveFrameBuffImage__FP9sceGsTex0iii
    inline constexpr Function<0x12fa70, int(Address intRect, int x, int y, int z, int alpha)> MGFillBox{}; // MGFillBox__FRC8CRect<i>UcUcUcUc
    inline constexpr Function<0x12fd30, void(int depth)> MGClearZBuffer{}; // MGClearZBuffer__Fi
    inline constexpr Function<0x130000, int(int clearR0, int clearG0, int clearB0, int clearA0)> MGClearScreen{}; // MGClearScreen__FUcUcUcUc
    inline constexpr Function<0x1303b0, void(Address frame2, Address point, Address normal)> MGDrawShadowFast{}; // MGDrawShadowFast__FP6CFramePfPf
    inline constexpr Function<0x1304d0, void(Address frame2, Address point, Address normal)> MGDrawShadowFast2{}; // MGDrawShadowFast2__FP6CFramePfPf
    inline constexpr Function<0x1305f0, void(Address frame2, Address point, Address normal)> MGDrawShadow{}; // MGDrawShadow__FP6CFramePfPf
    inline constexpr Function<0x130760, void(Address frame2)> MGDrawShade{}; // MGDrawShade__FP6CFrame
    inline constexpr Function<0x1308a0, void(Address gsTex0Reg)> MGBeginDrawShadow{}; // MGBeginDrawShadow__F9sceGsTex0
    inline constexpr Function<0x130b30, void(int shadowAlphaFar)> MGEndDrawShadow{}; // MGEndDrawShadow__FUc
    inline constexpr Function<0x130ef0, Pointer<CTexture>(Address self)> CTexture_construct{}; // __ct__8CTextureFv
    inline constexpr Function<0x130f20, void(Address self)> CTexture_Initialize{}; // Initialize__8CTextureFv
    inline constexpr Function<0x130f60, Pointer<CTextureBlock>(Address self)> CTextureBlock_construct{}; // __ct__13CTextureBlockFv
    inline constexpr Function<0x130f90, void(Address self)> CTextureBlock_Initialize{}; // Initialize__13CTextureBlockFv
    inline constexpr Function<0x130fc0, int(Address self, int fixVramTop)> CTextureManager_Initialize{}; // Initialize__15CTextureManagerFi
    inline constexpr Function<0x131130, void(Address self, Address bufBase, int bufSize)> CTextureManager_SetBuffer{}; // SetBuffer__15CTextureManagerFP1i
    inline constexpr Function<0x131180, int(Address self, Address name, int group)> CTextureManager_SearchTextureName{}; // SearchTextureName__15CTextureManagerFPci
    inline constexpr Function<0x131250, int(Address self, Address name, int group)> CTextureManager_GetTextureHandle{}; // GetTextureHandle__15CTextureManagerFPci
    inline constexpr Function<0x131290, Pointer<CTexture>(Address self, int textureHandle)> CTextureManager_GetTexture{}; // GetTexture__15CTextureManagerFi
    inline constexpr Function<0x1312d0, Pointer<CTexture>(Address self, Address name, int group)> CTextureManager_GetTexture2{}; // GetTexture__15CTextureManagerFPci
    inline constexpr Function<0x131320, Pointer<CTexture>(Address self, Address name)> CTextureManager_SearchTexture{}; // SearchTexture__15CTextureManagerFPc
    inline constexpr Function<0x1313b0, void(Address self, int id, Address name, Address image, int w, int h, int kind, Address clut, int unused, int mipCount, Address mip1, Address mip2, Address unused2, uint64_t tex1Bits, int raw)> CTextureManager_EnterTexture{}; // EnterTexture__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli
    inline constexpr Function<0x131b60, void(Address self, int block, Address name, Address pixels, int width, int height, int kind, Address clut, int unused, int mipCount, Address pixels1, Address pixels2, Address unused2, uint64_t tex1Bits, int preSwizzled)> CTextureManager_EnterTextureEX{}; // EnterTextureEX__15CTextureManagerFiPcPUciiiPUciiPUcPUcPUcUli
    inline constexpr Function<0x1320e0, void(Address self, Address name, Address image, int imageWidth, int imageHeight, int kind, Address clut, int unused, int mipCount, Address mip1, Address mip2, Address unused2, uint64_t tex1Bits, int raw)> CTextureManager_EnterFixTexture{}; // EnterFixTexture__15CTextureManagerFPcPUciiiPUciiPUcPUcPUcUli
    inline constexpr Function<0x132930, void(Address self, Address readBuffer)> CTextureManager_EnterFixTextureZ{}; // EnterFixTextureZ__15CTextureManagerFPUc
    inline constexpr Function<0x132ba0, void(Address self, Address name, int block, int arg10, int keepClut)> CTextureManager_EnterIMGFile{}; // EnterIMGFile__15CTextureManagerFPUciii
    inline constexpr Function<0x132e90, int(Address out, int bufferPointer, int pixelFormat, int bufferX, Address palette, int wordCount, int w, int h, int width, int height)> LoadImage{}; // LoadImage__FPUiiiiP1iiiii
    inline constexpr Function<0x133070, void(Address self, Address vif1Packet, int block)> CTextureManager_ReloadTexture{}; // ReloadTexture__15CTextureManagerFP13sceVif1Packeti
    inline constexpr Function<0x133580, void(Address self, int block)> CTextureManager_BeginEnterTextureBlock{}; // BeginEnterTextureBlock__15CTextureManagerFi
    inline constexpr Function<0x133620, void(Address self, int block)> CTextureManager_EndEnterTextureBlock{}; // EndEnterTextureBlock__15CTextureManagerFi
    inline constexpr Function<0x133700, int(Address self, int group)> CTextureManager_DeleteTextureBlock{}; // DeleteTextureBlock__15CTextureManagerFi
    inline constexpr Function<0x1337f0, int(Address self)> CTextureManager_CleanUpBuffer{}; // CleanUpBuffer__15CTextureManagerFv
    inline constexpr Function<0x133a60, int(Address self)> CTextureManager_CleanUpTextureList{}; // CleanUpTextureList__15CTextureManagerFv
    inline constexpr Function<0x133b50, int(Address text, Address out)> GetStr{}; // GetStr__FPcPc
    inline constexpr Function<0x133bb0, int(Address name, Address dummyName, Address out, Address out2, Address out3)> GetDummyInfo{}; // GetDummyInfo__FPcPcPiPiPi
    inline constexpr Function<0x133d30, void(Address self, int onlySlot, Address readBuffer)> CTextureManager_LoadTextureBlock{}; // LoadTextureBlock__15CTextureManagerFiPUi
    inline constexpr Function<0x133d60, void(Address self, int onlySlot, Address defaultLoadList, Address readBuffer)> CTextureManager_LoadTextureBlock3{}; // LoadTextureBlock__15CTextureManagerFiP16LOADTEXTURE_INFOPUi
    inline constexpr Function<0x133f20, int(Address self, int onlySlot, Address textureFileEntry)> CTextureManager_LoadTextureBlock2{}; // LoadTextureBlock__15CTextureManagerFiP17LOADTEXTURE_INFO2
    inline constexpr Function<0x1340c0, int(Address self, int slot, Address textureFileEntry)> CTextureManager_LoadTextureBlockEX{}; // LoadTextureBlockEX__15CTextureManagerFiP17LOADTEXTURE_INFO2
    inline constexpr Function<0x134260, void(Address self, Address defaultLoadList)> CTextureManager_EnterTextureFile{}; // EnterTextureFile__15CTextureManagerFP16LOADTEXTURE_INFO
    inline constexpr Function<0x134270, void(int width, int height, Address source, Address converted)> PageConv8to32{}; // PageConv8to32__FiiPUcPUc
    inline constexpr Function<0x134490, void(Address source, Address out)> BlockConv8to32{}; // BlockConv8to32__FPUcPUc
    inline constexpr Function<0x134530, int(int w, int h, Address mip, Address pixels)> Conv8to32{}; // Conv8to32__FiiPUcPUc
    inline constexpr Function<0x134750, void(Address self)> CTextureManager_print_buff_info{}; // print_buff_info__15CTextureManagerFv
    inline constexpr Function<0x134760, void(Address texture, Address textureName, Address tim2Header)> SetTextureInfo{}; // SetTextureInfo__FP8CTexturePcP8TM2_head
    inline constexpr Function<0x134a90, void(Address texture, Address textureHeader, Address tim2Header)> SetTextureInfo2{}; // SetTextureInfo__FP8CTexturePcPUc
    inline constexpr Function<0x134b50, void(Address self)> CVisual_Initialize{}; // Initialize__7CVisualFv
    inline constexpr Function<0x134b60, void(Address self)> CVisual_construct{}; // __ct__7CVisualFv
    inline constexpr Function<0x134bb0, int(Address self, Address unused)> CVisualVu1_RemakeData{}; // RemakeData__10CVisualVu1FPUi
    inline constexpr Function<0x134bc0, int(Address self, Address vif1Packet, Address matrix, Address mgRenderInfo2, Address program, Address colors, int colorCount, int keepLights)> CVisualVu1_DrawVu1{}; // DrawVu1__10CVisualVu1FP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii
    inline constexpr Function<0x134c90, int(Address out, Address matrix)> SetShadowData{}; // SetShadowData__FPUiPA4_f
    inline constexpr Function<0x134d40, int(Address out, Address material)> SetMaterial{}; // SetMaterial__FPUiP12MDT_MATERIAL
    inline constexpr Function<0x134dc0, int(Address visualVuData, uint64_t tex, uint64_t tex2)> SetTEX0{}; // SetTEX0__FPUiUlUl
    inline constexpr Function<0x134ec0, void(Address self)> CVisualVu1_Initialize{}; // Initialize__10CVisualVu1Fv
    inline constexpr Function<0x134f00, Pointer<CVisualVu1>(Address self)> CVisualVu1_construct{}; // __ct__10CVisualVu1Fv
    inline constexpr Function<0x134f50, void(Address self, Address mdtData)> CVisualMDTVu1_SetMDTDataAddress{}; // SetMDTDataAddress__13CVisualMDTVu1FPUi
    inline constexpr Function<0x134f60, int(Address self)> CVisualMDTVu1_GetMDTDataAddress{}; // GetMDTDataAddress__13CVisualMDTVu1Fv
    inline constexpr Function<0x134f70, void(Address self)> CVisualMDTVu1_Initialize{}; // Initialize__13CVisualMDTVu1Fv
    inline constexpr Function<0x134fb0, Pointer<CVisualMDTVu1>(Address self)> CVisualMDTVu1_construct{}; // __ct__13CVisualMDTVu1Fv
    inline constexpr Function<0x135000, int(Address self, Address current, Address matrix, Address mgRenderInfo2, Address program, Address unused, int unused2, int keepLights)> CVisualVu1_DrawVu12{}; // DrawVu1__10CVisualVu1FPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii
    inline constexpr Function<0x135970, int(int count, Address out, Address indexes, Address vertices, Address normals, Address texCoords, Address colors, int primitive)> SetVuData{}; // SetVuData__FiP1PUiP1P1P1P1i
    inline constexpr Function<0x135aa0, int(Address self, Address vuData, Address model, int unused, int unused2)> CVisualVu1_CreateVUdataFromMDT{}; // CreateVUdataFromMDT__10CVisualVu1FPUiPUiii
    inline constexpr Function<0x135e50, int(Address self, Address vuData, Address mdtData, int unused)> CVisualVu1_CreateVUdataFromMDTRemake{}; // CreateVUdataFromMDTRemake__10CVisualVu1FPUiPUii
    inline constexpr Function<0x1360e0, int(Address self, Address current, Address matrix, Address mgRenderInfo2, Address program, Address colors, int colorCount, int keepLights)> CVisualMDTVu1_DrawVu1{}; // DrawVu1__13CVisualMDTVu1FPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii
    inline constexpr Function<0x136200, int(Address self, Address vif1Packet, Address matrix, Address mgRenderInfo2, Address program, Address colors, int colorCount, int keepLights)> CVisualMDTVu1_DrawVu12{}; // DrawVu1__13CVisualMDTVu1FP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii
    inline constexpr Function<0x136240, int(Address self, Address unused)> CVisualMDTVu1_RemakeData{}; // RemakeData__13CVisualMDTVu1FPUi
    inline constexpr Function<0x136290, int(Address self, Address current, Address matrix, Address mgRenderInfo2, Address program, Address colors, int colorCount, int keepLights)> CVisualShadow_DrawVu1{}; // DrawVu1__13CVisualShadowFPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii
    inline constexpr Function<0x1363e0, int(Address self, Address vif1Packet, Address matrix, Address mgRenderInfo2, Address program, Address colors, int colorCount, int keepLights)> CVisualShadow_DrawVu12{}; // DrawVu1__13CVisualShadowFP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii
    inline constexpr Function<0x136530, int(Address self, Address vuData, Address model)> CVisualShadow_CreateVUdataShadow{}; // CreateVUdataShadow__13CVisualShadowFPUiPUi
    inline constexpr Function<0x136840, int(Address self, Address unused)> CVisualShadow_RemakeData{}; // RemakeData__13CVisualShadowFPUi
    inline constexpr Function<0x136890, int(Address self, Address vuData, Address mdtData, Address mgRenderInfo2, Address matrix)> CVisualShadow_CreateVUdataShadowCLIP{}; // CreateVUdataShadowCLIP__13CVisualShadowFPUiPUiP10RenderInfoPA4_f
    inline constexpr Function<0x1373e0, void(Float z, Address vector, Address vector2, Address vector3)> zcross{}; // zcross__FfPfPfPf
    inline constexpr Function<0x137440, int(Address matrix, Address matrix2, Address matrix3, Float z)> scissior{}; // scissior__FPA4_fPA4_fPA4_ff
    inline constexpr Function<0x137e80, void(Address self, Address unused)> CVisualVu1_SetMDTDataAddress{}; // SetMDTDataAddress__10CVisualVu1FPUi
    inline constexpr Function<0x137e90, int(Address self)> CVisualVu1_GetMDTDataAddress{}; // GetMDTDataAddress__10CVisualVu1Fv
    inline constexpr Function<0x137ea0, void(Address self)> CCharacter_ClearPointLight{}; // ClearPointLight__10CCharacterFv
    inline constexpr Function<0x137ee0, int(Address self, Address lightParams, Float nearDist, Float farDist, Float colorR, Float colorG, Float colorB, Float colorA)> CCharacter_SetPointLight{}; // SetPointLight__10CCharacterFPfffffff
    inline constexpr Function<0x137ff0, void(Address self, Address texAnimeData, int playerTexAnimeCount)> CCharacter_InitializeTexAnime{}; // InitializeTexAnime__10CCharacterFP13CTexAnimeDatai
    inline constexpr Function<0x138020, void(Address self)> CCharacter_ClearTexAnime{}; // ClearTexAnime__10CCharacterFv
    inline constexpr Function<0x138050, void(Address self, int frame2)> CCharacter_TextureAnime{}; // TextureAnime__10CCharacterFi
    inline constexpr Function<0x138080, void(Address self, int params)> CCharacter_TexAnimeOn{}; // TexAnimeOn__10CCharacterFi
    inline constexpr Function<0x1380b0, void(Address self, int params)> CCharacter_TexAnimeOff{}; // TexAnimeOff__10CCharacterFi
    inline constexpr Function<0x1380e0, void(Address self, Float frame2, Float frame3, int motion2)> CCharacter_SetFootSound{}; // SetFootSound__10CCharacterFffi
    inline constexpr Function<0x138210, void(Address self, int footSoundId)> CCharacter_SetFootSoundID{}; // SetFootSoundID__10CCharacterFi
    inline constexpr Function<0x138220, void(Address self, int on)> CCharacter_FootSoundEnable{}; // FootSoundEnable__10CCharacterFi
    inline constexpr Function<0x138230, void(Address self, int eventsOn)> CCharacter_EventEnable{}; // EventEnable__10CCharacterFi
    inline constexpr Function<0x138240, void(Address self, Float frame2, int kind, int sound2, int motion2)> CCharacter_SetEvent{}; // SetEvent__10CCharacterFfiii
    inline constexpr Function<0x138300, void(Address self, int motion2)> CCharacter_ClearEvent{}; // ClearEvent__10CCharacterFi
    inline constexpr Function<0x138370, void(Address self, Address camera2)> CCharacter_SetMotionCamera{}; // SetMotionCamera__10CCharacterFP7CCamera
    inline constexpr Function<0x1383b0, Pointer<MotionSlot>(Address self, int frame2, Address offset2, Address start, Address end, Address index)> CCharacter_GetMotionParam{}; // GetMotionParam__10CCharacterFiPiPiPiPi
    inline constexpr Function<0x138470, Pointer<MotionInfo>(Address self, int frame2)> CCharacter_GetMotionInfo{}; // GetMotionInfo__10CCharacterFi
    inline constexpr Function<0x1384e0, Float(Address self)> CCharacter_GetNowTime{}; // GetNowTime__10CCharacterFv
    inline constexpr Function<0x138530, void(Address self)> CCharacter_Step{}; // Step__10CCharacterFv
    inline constexpr Function<0x138c90, void(Address self)> CCharacter_ShadowStep{}; // ShadowStep__10CCharacterFv
    inline constexpr Function<0x138e50, void(Address self, int steps)> CCharacter_ClothStep{}; // ClothStep__10CCharacterFi
    inline constexpr Function<0x138f70, void(Address self, int floorOn)> CCharacter_ClothFloor{}; // ClothFloor__10CCharacterFi
    inline constexpr Function<0x138fb0, void(Address self, Float x, Float y, Float z)> CCharacter_SetPosition3{}; // SetPosition__10CCharacterFfff
    inline constexpr Function<0x139040, void(Address self, Address out)> CCharacter_GetWorldPosition{}; // GetWorldPosition__10CCharacterFPf
    inline constexpr Function<0x1390b0, void(Address self, Address out)> CCharacter_GetPosition{}; // GetPosition__10CCharacterFPf
    inline constexpr Function<0x1390e0, void(Address self, Address vector)> CCharacter_SetPosition{}; // SetPosition__10CCharacterFPf
    inline constexpr Function<0x139110, int(Address self, Address pos)> CCharacter_SetPosition2{}; // SetPosition__10CCharacterF11CVector3<f>
    inline constexpr Function<0x139150, void(Address self, Float x, Float y, Float z)> CCharacter_SetRotation3{}; // SetRotation__10CCharacterFfff
    inline constexpr Function<0x1391e0, void(Address self, Address vector)> CCharacter_SetRotation{}; // SetRotation__10CCharacterFPf
    inline constexpr Function<0x139210, int(Address self, Address angles)> CCharacter_SetRotation2{}; // SetRotation__10CCharacterF11CVector3<f>
    inline constexpr Function<0x139250, void(Address self, Float x, Float y, Float z)> CCharacter_SetScale2{}; // SetScale__10CCharacterFfff
    inline constexpr Function<0x1392e0, void(Address self, Address vector)> CCharacter_SetScale{}; // SetScale__10CCharacterFPf
    inline constexpr Function<0x139310, void(Address self)> CCharacter_Draw{}; // Draw__10CCharacterFv
    inline constexpr Function<0x139700, void(Address self)> CCharacter_DrawShadow{}; // DrawShadow__10CCharacterFv
    inline constexpr Function<0x1397f0, int(Address self, Address readBuffer, Address packNames, Address alloc, Address alloc2)> CCharacter_LoadPackData{}; // LoadPackData__10CCharacterFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>
    inline constexpr Function<0x139820, void(Address self, Address pack, Address name, Address alloc, Address motionAlloc, Address c)> CCharacter_LoadPackData2{}; // LoadPackData__10CCharacterFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P14CDataAlloc2<1>
    inline constexpr Function<0x139850, void(Address self, Address pack, Address name, Address alloc, int textureBlock, Address d, int flags)> CCharacter_LoadPackData23{}; // LoadPackData2__10CCharacterFPUiPcP14CDataAlloc2<1>iP14CDataAlloc2<1>i
    inline constexpr Function<0x139890, void(Address self, Address pack, Address name, Address alloc, int textureBlock, Address d, int keepTextures, int flags)> CCharacter_LoadPackData3{}; // LoadPackData3__10CCharacterFPUiPcP14CDataAlloc2<1>iP14CDataAlloc2<1>ii
    inline constexpr Function<0x1398d0, void(Address self, int slot)> CCharacter_DeleteExtendTexture{}; // DeleteExtendTexture__10CCharacterFi
    inline constexpr Function<0x139990, void(Address self)> CCharacter_DeleteExtendMotion{}; // DeleteExtendMotion__10CCharacterFv
    inline constexpr Function<0x1399d0, int(Address self)> CCharacter_Initialize{}; // Initialize__10CCharacterFv
    inline constexpr Function<0x139ca0, void(Address self)> CMainChara_Draw{}; // Draw__10CMainCharaFv
    inline constexpr Function<0x139cc0, int(Address self)> CMainChara_Initialize{}; // Initialize__10CMainCharaFv
    inline constexpr Function<0x139d10, void(Address chara2, Address pack, Address name, Address alloc, Address motionAlloc, Address c, int textureBlock, Address d, int flags, int keepTextures)> ReadInfo{}; // ReadInfo__FP10CCharacterPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P14CDataAlloc2<1>iP14CDataAlloc2<1>ii
    inline constexpr Function<0x139f70, void(Address args)> CommandVERTEX_ANIME{}; // CommandVERTEX_ANIME__FPPv
    inline constexpr Function<0x139f90, void(Address args)> CommandSHADOW_VERTEX_ANIME{}; // CommandSHADOW_VERTEX_ANIME__FPPv
    inline constexpr Function<0x139fb0, void(Address args)> CommandMODEL{}; // CommandMODEL__FPPv
    inline constexpr Function<0x13a190, void(Address args)> CommandSHADOW_MODEL{}; // CommandSHADOW_MODEL__FPPv
    inline constexpr Function<0x13a230, void(Address args)> CommandMOTION{}; // CommandMOTION__FPPv
    inline constexpr Function<0x13a420, void(Address args)> CommandSHADOW_MOTION{}; // CommandSHADOW_MOTION__FPPv
    inline constexpr Function<0x13a610, void(Address args)> CommandKEY_START{}; // CommandKEY_START__FPPv
    inline constexpr Function<0x13a660, void(Address args)> CommandKEY{}; // CommandKEY__FPPv
    inline constexpr Function<0x13a6e0, void(Address args)> CommandMOTION_END{}; // CommandMOTION_END__FPPv
    inline constexpr Function<0x13a840, void(Address args)> CommandCLOTH{}; // CommandCLOTH__FPPv
    inline constexpr Function<0x13a8d0, void(Address args)> CommandBODY_SIZE{}; // CommandBODY_SIZE__FPPv
    inline constexpr Function<0x13a910, void(Address args)> CommandALLOC_MDT{}; // CommandALLOC_MDT__FPPv
    inline constexpr Function<0x13a960, void(Address args)> CommandALLOC_DBUFF{}; // CommandALLOC_DBUFF__FPPv
    inline constexpr Function<0x13a9b0, void(Address args)> CommandALLOC_SHADOW_MDT{}; // CommandALLOC_SHADOW_MDT__FPPv
    inline constexpr Function<0x13aa00, void(Address args)> CommandALLOC_SHADOW_DBUFF{}; // CommandALLOC_SHADOW_DBUFF__FPPv
    inline constexpr Function<0x13aa50, void(Address args)> CommandIMG{}; // CommandIMG__FPPv
    inline constexpr Function<0x13ab10, void(Address args)> CommandIMG_END{}; // CommandIMG_END__FPPv
    inline constexpr Function<0x13ac50, void(Address args)> CommandFOOT{}; // CommandFOOT__FPPv
    inline constexpr Function<0x13ac90, void(Address args)> CommandEVENT{}; // CommandEVENT__FPPv
    inline constexpr Function<0x13ace0, int(Address inputText, Address argKinds, Address args)> GetArg{}; // GetArg__FR9input_strPiPPv
    inline constexpr Function<0x13b020, int(Address inputText, Address out)> SearchCommand{}; // SearchCommand__FR9input_strPi
    inline constexpr Function<0x13b170, int(Address inputText)> SkipSpace{}; // SkipSpace__FR9input_str
    inline constexpr Function<0x13b210, int(int c)> CheckChar{}; // CheckChar__Fc
    inline constexpr Function<0x13b270, void(Address inputText)> PreProcess{}; // PreProcess__FR9input_str
    inline constexpr Function<0x13b3e0, void(Address, Address, Address)> StretchBind2{}; // StretchBind2__FPfPfPf
    inline constexpr Function<0x13b450, Float(Address)> vuabs{}; // vuabs__FPf
    inline constexpr Function<0x13b480, void(Address, Address)> CWind_SetDir{}; // SetDir__5CWindFPf
    inline constexpr Function<0x13b4b0, void(Address self, Float velocity)> CWind_SetVelocity{}; // SetVelocity__5CWindFf
    inline constexpr Function<0x13b4c0, void(Address self, Address out)> CWind_GetWind{}; // GetWind__5CWindFPf
    inline constexpr Function<0x13b4f0, void(Address self, Address out)> CWind_GetWindNoise{}; // GetWindNoise__5CWindFPf
    inline constexpr Function<0x13b530, void(Address self)> CWind_Step{}; // Step__5CWindFv
    inline constexpr Function<0x13b5e0, void(Address self)> CWind_construct{}; // __ct__5CWindFv
    inline constexpr Function<0x13b640, void(Address self)> CCloth_Draw{}; // Draw__6CClothFv
    inline constexpr Function<0x13b7a0, void(Address self)> CCloth_Clear{}; // Clear__6CClothFv
    inline constexpr Function<0x13b8a0, void(Address self, int steps)> CCloth_Step{}; // Step__6CClothFi
    inline constexpr Function<0x13c470, int(Address self, Address current, Address matrix, Address mgRenderInfo2, Address program, Address colors, int unused, int colorCount)> CCloth_DrawVu1{}; // DrawVu1__6CClothFPUiPA4_fP10RenderInfo11VU1_PROGRAMP1ii
    inline constexpr Function<0x13c530, int(Address self, Address vif1Packet, Address matrix, Address mgRenderInfo2, Address program, Address colors, int unused, int colorCount)> CCloth_DrawVu12{}; // DrawVu1__6CClothFP13sceVif1PacketPA4_fP10RenderInfo11VU1_PROGRAMP1ii
    inline constexpr Function<0x13c5f0, int(Address self, Address out)> CCloth_CreateVUData{}; // CreateVUData__6CClothFPUi
    inline constexpr Function<0x13c9b0, void(Address self)> CCloth_InitParam{}; // InitParam__6CClothFv
    inline constexpr Function<0x13cb70, Pointer<CCloth>(Address self, int rows, int columns, Float a3)> CCloth_construct{}; // __ct__6CClothFiif
    inline constexpr Function<0x13cbf0, void(Address self, Address dataAlloc)> CCloth_Initialize{}; // Initialize__6CClothFP14CDataAlloc2<1>
    inline constexpr Function<0x13d050, void(Address self, Address mdtHeader, Address alloc)> CCloth_Initialize2{}; // Initialize__6CClothFP10MDT_HEADERP14CDataAlloc2<1>
    inline constexpr Function<0x13d250, int(Address self, Address vector, Address vector2)> CBound_InCheck{}; // InCheck__6CBoundFPfPf
    inline constexpr Function<0x13d4c0, void(Address self, Address frame2, Address a, Address b, Address upVector, Float sizeX, Float sizeY)> CBound_SetDir3{}; // SetDir__6CBoundFP6CFramePfPfPfff
    inline constexpr Function<0x13d5c0, void(Address self, Address a, Address b, Address upVector)> CBound_ChangeDir{}; // ChangeDir__6CBoundFPfPfPf
    inline constexpr Function<0x13d630, void(Address self)> CBound_UpDateDir{}; // UpDateDir__6CBoundFv
    inline constexpr Function<0x13d840, void(Address self, Address eye, Address at2)> CBound_SetDir2{}; // SetDir__6CBoundFPfPf
    inline constexpr Function<0x13d8a0, void(Address self, Address direction)> CBound_SetDir{}; // SetDir__6CBoundFPf
    inline constexpr Function<0x13d9f0, void(Address self)> CBound_UpDateDirPos{}; // UpDateDirPos__6CBoundFv
    inline constexpr Function<0x13dc70, void(Address self)> CBound_UpDate{}; // UpDate__6CBoundFv
    inline constexpr Function<0x13dcf0, void(Address self)> CBound_InitParam{}; // InitParam__6CBoundFv
    inline constexpr Function<0x13dd70, Pointer<CBound>(Address self, Float sizeX, Float sizeY, Float sizeZ)> CBound_construct{}; // __ct__6CBoundFfff
    inline constexpr Function<0x13de90, int(Address self)> CBound_Sizeof{}; // Sizeof__6CBoundFv
    inline constexpr Function<0x13dea0, void(Address vif1Packet)> openGiftag{}; // openGiftag__FP13sceVif1Packet
    inline constexpr Function<0x13df00, void(Address vif1Packet)> closeGiftag{}; // closeGiftag__FP13sceVif1Packet
    inline constexpr Function<0x13df40, void(Address self)> CDebugFont_Draw{}; // Draw__10CDebugFontFv
    inline constexpr Function<0x13e4e0, int(Address edPtsBuffer, Address mapPartsInfo)> SearchPTS{}; // SearchPTS__FPUiPc
    inline constexpr Function<0x13e5c0, int(Address pts, int index)> SearchPTS2{}; // SearchPTS__FPUii
    inline constexpr Function<0x13e610, void(Address self, Float speed2)> CDispCtrl_FadeOutStart{}; // FadeOutStart__9CDispCtrlFf
    inline constexpr Function<0x13e630, void(Address self, Float speed2)> CDispCtrl_FadeInStart{}; // FadeInStart__9CDispCtrlFf
    inline constexpr Function<0x13e650, void(Address self, Float rate)> CDispCtrl_FadeInit{}; // FadeInit__9CDispCtrlFf
    inline constexpr Function<0x13e670, Float(Address self)> CDispCtrl_GetRate{}; // GetRate__9CDispCtrlFv
    inline constexpr Function<0x13e680, void(Address self, Address packet)> CDispCtrl_FadeOut{}; // FadeOut__9CDispCtrlFP13sceVif1Packet
    inline constexpr Function<0x13e7f0, void(Address self, Address packet)> CDispCtrl_FadeIn{}; // FadeIn__9CDispCtrlFP13sceVif1Packet
    inline constexpr Function<0x13e950, void(Address dataFileHeader, Address dataFileRecord)> copy_data_head{}; // copy_data_head__FP11DATA_HEADERP16DATA_HEADER_READ
    inline constexpr Function<0x13e980, int(Address path)> SearchFile{}; // SearchFile__FPc
    inline constexpr Function<0x13ea50, void()> InitReadBG{}; // InitReadBG__Fv
    inline constexpr Function<0x13eab0, int(Address path, Address dest, Address size)> LoadFileBG{}; // LoadFileBG__FPcP1Pi
    inline constexpr Function<0x13ec60, Pointer<ReadBGRequest>(int menuCharaSlot)> GetReadBGFile{}; // GetReadBGFile__Fi
    inline constexpr Function<0x13ecc0, void()> StartReadBG{}; // StartReadBG__Fv
    inline constexpr Function<0x13ece0, void()> ReadBG{}; // ReadBG__Fv
    inline constexpr Function<0x13ee30, int()> ReadBGSync{}; // ReadBGSync__Fv
    inline constexpr Function<0x13eec0, int()> BreakReadBG{}; // BreakReadBG__Fv
    inline constexpr Function<0x13eef0, Pointer<NameTree>(Address nameTree, Address text)> search_tree{}; // search_tree__FP9NAME_TREEPc
    inline constexpr Function<0x13ef80, void(Address nameTree, Address firstChild)> add_tree{}; // add_tree__FP9NAME_TREEP9NAME_TREE
    inline constexpr Function<0x13efd0, void(Address index, int size, Address tree)> create_word_tree{}; // create_word_tree__FPciPc
    inline constexpr Function<0x13f210, void()> InitCDFile{}; // InitCDFile__Fv
    inline constexpr Function<0x13f350, void()> InitMemoryFile{}; // InitMemoryFile__Fv
    inline constexpr Function<0x13f360, int(Address file, Address readBuffer, Address size)> LoadFile{}; // LoadFile__FPcPvPi
    inline constexpr Function<0x13f3d0, int(Address file, Address dest, Address size, int unused)> LoadFile2{}; // LoadFile2__FPcPvPii
    inline constexpr Function<0x13f560, int(Address path, Address dest, Address size)> CDRead{}; // CDRead__FPcPUiPi
    inline constexpr Function<0x13f620, void(Address fileName, Address data, int size)> WriteFile{}; // WriteFile__FPcPvi
    inline constexpr Function<0x13f6a0, void(Address path, Address dest, Address size)> LoadPackFile{}; // LoadPackFile__FPcPUiPi
    inline constexpr Function<0x13f6f0, int(Address name, Address size)> GetPackFile{}; // GetPackFile__FPcPi
    inline constexpr Function<0x13f720, int(Address readBuffer, Address fileName, Address size)> GetPackFile2{}; // GetPackFile__FPUiPcPi
    inline constexpr Function<0x13f800, int(Address pack, int fileNo, Address out, Address out2)> GetPackFile3{}; // GetPackFile__FPUiiPPcPi
    inline constexpr Function<0x13f870, int(Address pack, Address extension, Address out, int maxFiles, Address out2, Address out3)> GetPackFileExt{}; // GetPackFileExt__FPUiPcPPUiiPiPPc
    inline constexpr Function<0x13f9c0, int(Address cframe, Address in, Address alloc)> InitCloth{}; // InitCloth__FP9CFrameVu1R9input_strP14CDataAlloc2<1>
    inline constexpr Function<0x13fb80, void(Address args)> CommandSIZE{}; // CommandSIZE__FPPv
    inline constexpr Function<0x13fbe0, void(Address args)> CommandFRAME{}; // CommandFRAME__FPPv
    inline constexpr Function<0x13fc60, void(Address args)> CommandNORMAL{}; // CommandNORMAL__FPPv
    inline constexpr Function<0x13fc80, void(Address args)> CommandFOLLOW{}; // CommandFOLLOW__FPPv
    inline constexpr Function<0x13fcc0, void(Address args)> CommandK{}; // CommandK__FPPv
    inline constexpr Function<0x13fd00, void(Address args)> CommandWINDEFFECT{}; // CommandWINDEFFECT__FPPv
    inline constexpr Function<0x13fd20, void(Address args)> CommandGRAVITY{}; // CommandGRAVITY__FPPv
    inline constexpr Function<0x13fd60, void(Address args)> CommandPOLYDIVE{}; // CommandPOLYDIVE__FPPv
    inline constexpr Function<0x13fdb0, void(Address args)> CommandBOUND{}; // CommandBOUND__FPPv
    inline constexpr Function<0x140000, int(Address inputText, Address argKinds, Address args)> GetArg2{}; // GetArg__FR9input_strPiPPv
    inline constexpr Function<0x140320, int(Address inputText, Address out)> SearchCommand2{}; // SearchCommand__FR9input_strPi
    inline constexpr Function<0x140470, int(Address inputText)> SkipSpace2{}; // SkipSpace__FR9input_str
    inline constexpr Function<0x140510, int(int token)> CheckChar2{}; // CheckChar__Fc
    inline constexpr Function<0x140570, int(Float stick, Float lYf, Address motionInfo)> keyCtrl{}; // keyCtrl__FffP11MOTION_INFO
    inline constexpr Function<0x140660, int(Address vif1Packet, int tex, int tex2, int sourceFormat, Address intRect, int tex3, int tex4, int destFormat, int slotPos, int slotPos2, int pixelOrder)> MoveImageTest{}; // MoveImageTest__FP13sceVif1PacketiiiRC8CRect<i>iiiiii
    inline constexpr Function<0x140810, Float(Address frameVu1, Float y)> unitRotation{}; // unitRotation__FP9CFrameVu1f
    inline constexpr Function<0x140aa0, void(int mainMode)> LoadOverlay{}; // LoadOverlay__Fi
    inline constexpr Function<0x140b90, void()> init_all{}; // init_all__Fv
    inline constexpr Function<0x140da0, void(Address vif1Packet)> SetEnv{}; // SetEnv__FP13sceVif1Packet
    inline constexpr Function<0x140e90, void()> LoadSndTxt{}; // LoadSndTxt__Fv
    inline constexpr Function<0x140f20, void(int on)> PlayTimeCountFlag{}; // PlayTimeCountFlag__Fi
    inline constexpr Function<0x140f30, void(int unused)> PlayTimeCount{}; // PlayTimeCount__Fi
    inline constexpr Function<0x140f70, void()> LoadSystemMessage{}; // LoadSystemMessage__Fv
    inline constexpr Function<0x141080, void()> initialize_data{}; // initialize_data__Fv
    inline constexpr Function<0x1410b0, void()> game_main{}; // main
    inline constexpr Function<0x141d30, void(int nextMapNo, int startEventNo)> MapJump{}; // MapJump__Fii
    inline constexpr Function<0x141d40, void()> MenuInit{}; // MenuInit__Fv
    inline constexpr Function<0x141e60, int()> MenuLoop{}; // MenuLoop__Fv
    inline constexpr Function<0x1427a0, void()> MemCheckInit{}; // MemCheckInit__Fv
    inline constexpr Function<0x142880, int()> MemCheckLoop{}; // MemCheckLoop__Fv
    inline constexpr Function<0x142b00, void()> InitSave{}; // InitSave__Fv
    inline constexpr Function<0x142c10, int()> LoopSave{}; // LoopSave__Fv
    inline constexpr Function<0x142c50, void()> TrialEndInit{}; // TrialEndInit__Fv
    inline constexpr Function<0x142c60, int()> TrialEndLoop{}; // TrialEndLoop__Fv
    inline constexpr Function<0x142c70, void()> TrialStart{}; // TrialStart__Fv
    inline constexpr Function<0x142c80, int()> CheckTrialEnd{}; // CheckTrialEnd__Fv
    inline constexpr Function<0x142c90, void(Address self, Address character2)> MAP_NPC_MODEL_assign{}; // __as__13MAP_NPC_MODELFRC13MAP_NPC_MODEL
    inline constexpr Function<0x142da0, void(Address self, Address character2)> CCharacter_assign{}; // __as__10CCharacterFRC10CCharacter
    inline constexpr Function<0x1431e0, void(Address self, Address from)> CObject_assign{}; // __as__7CObjectFRC7CObject
    inline constexpr Function<0x143260, void(Address self, Address water)> CWater_assign{}; // __as__6CWaterFR6CWater
    inline constexpr Function<0x143360, void(Address self, Address visual)> CVisualPolyVu1_assign{}; // __as__14CVisualPolyVu1FRC14CVisualPolyVu1
    inline constexpr Function<0x143390, void(Address self, Address visual)> CVisualVu1_assign{}; // __as__10CVisualVu1FRC10CVisualVu1
    inline constexpr Function<0x1433f0, void(Address self, Address visual)> CVisual_assign{}; // __as__7CVisualFRC7CVisual
    inline constexpr Function<0x143410, Pointer<CategoryAttr>(Address self)> CategoryAttr_construct{}; // __ct__12CategoryAttrFv
    inline constexpr Function<0x143440, void(Address self)> CategoryAttr_Initialize{}; // Initialize__12CategoryAttrFv
    inline constexpr Function<0x143460, Pointer<CBombEffect>(Address self)> CBombEffect_construct{}; // __ct__11CBombEffectFv
    inline constexpr Function<0x143490, void(Address self)> CBombEffect_Initialize{}; // Initialize__11CBombEffectFv
    inline constexpr Function<0x1434c0, Pointer<CMajinBeem>(Address self)> CMajinBeem_construct{}; // __ct__10CMajinBeemFv
    inline constexpr Function<0x1434f0, void(Address self)> CMajinBeem_Initialize{}; // Initialize__10CMajinBeemFv
    inline constexpr Function<0x143500, Pointer<DngNpc>(Address self)> MAP_NPC_MODEL_construct{}; // __ct__13MAP_NPC_MODELFv
    inline constexpr Function<0x143530, void(Address self)> CCharacter_construct{}; // __ct__10CCharacterFv
    inline constexpr Function<0x143610, int(Address self)> MotionParam_construct{}; // __ct__11MotionParamFv
    inline constexpr Function<0x143620, void(Address self)> CTextureAnime_construct{}; // __ct__13CTextureAnimeFv
    inline constexpr Function<0x143650, void(Address self)> CObject_construct{}; // __ct__7CObjectFv
    inline constexpr Function<0x143680, Pointer<CShotEffect>(Address self)> CSHOT_EFFECT_construct{}; // __ct__12CSHOT_EFFECTFv
    inline constexpr Function<0x1436e0, Pointer<CHitMark>(Address self)> CHitMark_construct{}; // __ct__8CHitMarkFv
    inline constexpr Function<0x143720, void(Address self, int size)> CDataAlloc_1_6000_Alloc{}; // Alloc__18CDataAlloc<1,6000>Fi
    inline constexpr Function<0x143790, void(Address self)> CDataAlloc_1_6000_Align64{}; // Align64__18CDataAlloc<1,6000>Fv
    inline constexpr Function<0x143820, Pointer<CDataAlloc2>(Address self)> CDataAlloc2_1_construct{}; // __ct__14CDataAlloc2<1>Fv
    inline constexpr Function<0x143850, void(Address self)> CDataAlloc_1_6000_construct{}; // __ct__18CDataAlloc<1,6000>Fv
    inline constexpr Function<0x143870, int(Address self, int object, Address frames, int category, int index)> CMap_SetObject2{}; // SetObject__4CMapFiP9CFrameVu1ii
    inline constexpr Function<0x1438f0, Pointer<CMapObject>(Address self, Address frames, int category, int index)> CMap_SetObject{}; // SetObject__4CMapFP9CFrameVu1ii
    inline constexpr Function<0x143980, Pointer<CMapObject>(Address self, int opMdsListA)> CMap_GetObject{}; // GetObject__4CMapFi
    inline constexpr Function<0x1439c0, void(Address self)> CMap_Draw{}; // Draw__4CMapFv
    inline constexpr Function<0x143aa0, void(Address self)> CMap_Initialize{}; // Initialize__4CMapFv
    inline constexpr Function<0x143b50, int(Address self)> CSound_GetMidiState{}; // GetMidiState__6CSoundFv
    inline constexpr Function<0x143b60, Pointer<uint16_t>(Address self)> CSound_GetSeInfTbl{}; // GetSeInfTbl__6CSoundFv
    inline constexpr Function<0x143b70, int(Address self, int program, int note)> CSound_GetSeNo{}; // GetSeNo__6CSoundFii
    inline constexpr Function<0x143bf0, int(Address self, int core)> CSound_StopVoice{}; // StopVoice__6CSoundFi
    inline constexpr Function<0x143c50, int(Address self, int core, int reverbMode, int reverbDepth)> CSound_SetReverb{}; // SetReverb__6CSoundFiii
    inline constexpr Function<0x143d70, int(int r4, int r5, int r6, int r7)> set_spu{}; // set_spu__Fiiii
    inline constexpr Function<0x143ee0, void(int packFile, int size, int packFile2, int headSize)> TransHdBd{}; // TransHdBd__Fiiii
    inline constexpr Function<0x1440d0, int(Address self, Address fileName, Address readBuffer)> CSound_LoadSoundFileFromPack{}; // LoadSoundFileFromPack__6CSoundFPcPUi
    inline constexpr Function<0x144a90, void(Address self, Address file, Address readBuffer)> CSound_LoadSqInf{}; // LoadSqInf__6CSoundFPcPUi
    inline constexpr Function<0x144bc0, void(Address self, Address file, Address readBuffer)> CSound_LoadSeInf{}; // LoadSeInf__6CSoundFPcPUi
    inline constexpr Function<0x144d60, void(Address self, int r, int r2, int r3, int r4)> CSound_Init{}; // Init__6CSoundFiiii
    inline constexpr Function<0x145220, int(Address self, int portNo, int bankACount)> CSound_SQ_Play{}; // SQ_Play__6CSoundFii
    inline constexpr Function<0x1453f0, void(Address self, int portNo, int bankACount, int bankAIop)> CSound_SQ_Play2{}; // SQ_Play__6CSoundFiii
    inline constexpr Function<0x1455a0, void(Address self, int portNo)> CSound_SQ_RePlay{}; // SQ_RePlay__6CSoundFi
    inline constexpr Function<0x1455f0, int(Address self, int portNo, int program, int note, int pan, int pan3, int volume, int pan2)> CSound_SE_Play4{}; // SE_Play__6CSoundFiiiiiii
    inline constexpr Function<0x1457c0, int(Address self, int portNo, int entry, int pan)> CSound_SE_Play{}; // SE_Play__6CSoundFiii
    inline constexpr Function<0x145820, int(Address self, int portNo, int program, int note, int volume, int pan)> CSound_SE_Play3{}; // SE_Play__6CSoundFiiiii
    inline constexpr Function<0x145850, void(Address self, int portNo, int program, int note, int pan)> CSound_SE_Play2{}; // SE_Play__6CSoundFiiii
    inline constexpr Function<0x145880, void(Address self, int portNo, int program, int note, int seNo, int volume)> CSound_SE_SetVol{}; // SE_SetVol__6CSoundFiiiii
    inline constexpr Function<0x145990, int(Address self, int portNo, int program, int note, int sndGetPanf, int pan)> CSound_SE_SetPan2{}; // SE_SetPan__6CSoundFiiiii
    inline constexpr Function<0x145aa0, void(Address self, int portNo, int entry, int sndGetPanf, int pan)> CSound_SE_SetPan{}; // SE_SetPan__6CSoundFiiii
    inline constexpr Function<0x145af0, int(Address self, int portNo, int seArg, int sePlay, int pan)> CSound_SE_Stop{}; // SE_Stop__6CSoundFiiii
    inline constexpr Function<0x145bf0, void(Address self, int portNo, Float fadeCh0Step, int fadeCh0Target)> CSound_Fade{}; // Fade__6CSoundFifi
    inline constexpr Function<0x145f20, void(Address self)> CSound_Step{}; // Step__6CSoundFv
    inline constexpr Function<0x146910, void(Address self, int portNo)> CSound_Stop{}; // Stop__6CSoundFi
    inline constexpr Function<0x146960, int(Address self, int portNo, int bankAIop)> CSound_SetVol{}; // SetVol__6CSoundFii
    inline constexpr Function<0x146990, void(Address self, int bankAIop)> CSound_SetStereoMode{}; // SetStereoMode__6CSoundFi
    inline constexpr Function<0x1469c0, void(Address self, int packFile, int size, int packFile2, int headSize)> CSound_LoadHdBd_A{}; // LoadHdBd_A__6CSoundFiiii
    inline constexpr Function<0x146b40, void(Address self, int packFile, int size, int packFile2, int headSize)> CSound_LoadHdBd_C{}; // LoadHdBd_C__6CSoundFiiii
    inline constexpr Function<0x146d70, void(Address self, int packFile, int size, int packFile2, int headSize)> CSound_LoadHdBd_E{}; // LoadHdBd_E__6CSoundFiiii
    inline constexpr Function<0x146ef0, void(Address self, int packFile, int size, int packFile2, int headSize)> CSound_LoadHdBd_G{}; // LoadHdBd_G__6CSoundFiiii
    inline constexpr Function<0x147070, void(Address self, int packFile, int size, int packFile2, int headSize)> CSound_LoadHdBd_I{}; // LoadHdBd_I__6CSoundFiiii
    inline constexpr Function<0x1472e0, void(Address self, int packFile, int size, int packFile2, int headSize)> CSound_LoadHdBd_M{}; // LoadHdBd_M__6CSoundFiiii
    inline constexpr Function<0x147450, void(Address self, int packFile, int size, int packFile2, int headSize)> CSound_LoadHdBd{}; // LoadHdBd_Q__6CSoundFiiii
    inline constexpr Function<0x1475c0, void(Address self, int packFile, int size, int packFile2, int headSize)> CSound_LoadHdBd_S{}; // LoadHdBd_S__6CSoundFiiii
    inline constexpr Function<0x147730, void(Address self, int packFile, int size)> CSound_LoadSeq_A{}; // LoadSeq_A__6CSoundFii
    inline constexpr Function<0x1477f0, void(Address self, int packFile, int size)> CSound_LoadSeq_E{}; // LoadSeq_E__6CSoundFii
    inline constexpr Function<0x1478b0, void(Address self, int packFile, int size)> CSound_LoadSeq_I{}; // LoadSeq_I__6CSoundFii
    inline constexpr Function<0x147970, int()> ezMidiInit{}; // ezMidiInit__Fv
    inline constexpr Function<0x147a00, int(int command, int bankAIop)> ezMidi{}; // ezMidi__Fii
    inline constexpr Function<0x147ae0, int(Address addr, Address packFile, int size)> ezTransToIOP{}; // ezTransToIOP__FPvPvi
    inline constexpr Function<0x147b70, void(Address from, Address to, Float t, Address out)> QuatSlerp{}; // QuatSlerp__FPfPffPf
    inline constexpr Function<0x147d20, int(Address frames, Address motionState, Address motionKeyList)> MotionProc{}; // MotionProc__FP6CFrameP12MOTION_STATEP8Mot_List
    inline constexpr Function<0x148860, int(Address frames, Address type, Address inf, Address list)> MotionProc2{}; // MotionProc2__FP6CFrameP14tagMOTION_TYPEP12tagFRAME_INFP8Mot_List
    inline constexpr Function<0x148d00, void(Address frame2, Address type, Address motionInfo, Address motionState, Address inf)> SetMotionEX{}; // SetMotionEX__FP6CFrameP14tagMOTION_TYPEP11MOTION_INFOP12MOTION_STATEP12tagFRAME_INF
    inline constexpr Function<0x149090, int(Address motionType, Address dataAlloc2, Address motionFileInfo)> CreateAnimeDataEX{}; // CreateAnimeDataEX__FP14tagMOTION_TYPEP14CDataAlloc2<1>P16MOTION_FILE_INFO
    inline constexpr Function<0x149300, int(Address frame2, Address motionTypes, Address dataAlloc2, Address animeData)> AnimeDataInit{}; // AnimeDataInit__FP6CFrameP14tagMOTION_TYPEP14CDataAlloc2<1>PP12tagFRAME_INF
    inline constexpr Function<0x1493a0, int(Address frames, Address motionType, Address dataAlloc2, Address frameInf)> AnimeDataInit2{}; // AnimeDataInit__FP6CFrameP14tagMOTION_TYPEP14CDataAlloc2<1>P12tagFRAME_INF
    inline constexpr Function<0x1496c0, int(Address motionInfo, Address motionState)> NextMotionTime_GET_EX{}; // NextMotionTime_GET_EX__FP11MOTION_INFOP12MOTION_STATE
    inline constexpr Function<0x149790, void(Address matrix, Address dir, Float acosf2)> SetRotationMatrixFromDir{}; // SetRotationMatrixFromDir__FPA4_fPff
    inline constexpr Function<0x149910, void(Address frameVu1, Address lookPoint, Address lookConstraint)> LookAt{}; // LookAt__FP9CFrameVu1Pf16_FRAMECONSTRAINT
    inline constexpr Function<0x149bd0, void(Address frameVu, Address frameVu1, Address lookConstraint)> LookAt2{}; // LookAt__FP9CFrameVu1P9CFrameVu116_FRAMECONSTRAINT
    inline constexpr Function<0x149c30, int(Address collisionPoly, Address boxCorners, Address cpoly2, int cpolyCount)> PickUpNearPoly{}; // PickUpNearPoly__FP6CCPoly7CBoxVu0P6CCPolyi
    inline constexpr Function<0x149d50, int(Address polys, int pickUpCameraPoly, Address vector, Address q, Address hitPoint, int nearest, int skipAttr)> CheckHit{}; // CheckHit__FP6CCPolyiPfPfPfii
    inline constexpr Function<0x14a080, int(Address n1_Alloc, int pickUpCameraPoly, Address vector, Float fall, Address out, int skipAttr)> CheckHitVertical{}; // CheckHitVertical__FP6CCPolyiPffPfi
    inline constexpr Function<0x14a230, int(Address n1_Alloc, int collision, Address ref, Address q, int maxHits, Address hitPolys, Address matrix, int side, int skipAttr)> CheckHits{}; // CheckHits__FP6CCPolyiPfPfiPiPA4_fii
    inline constexpr Function<0x14a680, void(Address vector, Address vector2, Address vector3, Address moveCheckInfo, Address collisionPoly, int dunMoveCount, int skipAttr)> MoveCheck{}; // MoveCheck__FPfPfPfP13MoveCheckInfoP6CCPolyii
    inline constexpr Function<0x14abb0, int(Address position, Float depth, Address collisionPoly, Address footPoint, Address n1_Alloc, int pickUpCameraPoly, int arg9)> GetFootPoly{}; // GetFootPoly__FPffP6CCPolyPfP6CCPolyii
    inline constexpr Function<0x14ad90, int(Address pos, Address ray, Address collisionPoly, Address out, Address hitPos, Address n1_Alloc, int pickUpCameraPoly, int arg9)> GetEventPoly{}; // GetEventPoly__FPfPfP6CCPolyPiPfP6CCPolyii
    inline constexpr Function<0x14af70, int(Address n1_Alloc, int pickUpNearPoly, Address pos, Float radius, Address vector, int skipAttr)> CheckWidth{}; // CheckWidth__FP6CCPolyiPffPfi
    inline constexpr Function<0x14b830, int(Address n1_Alloc, int pickUpCameraPoly, Address pos, Float width, Address vector, int skipAttr)> CheckCameraWidth{}; // CheckCameraWidth__FP6CCPolyiPffPfi
    inline constexpr Function<0x14c220, void(Address vif1Packet, Address texture)> set2DSprite_Start{}; // set2DSprite_Start__FP13sceVif1PacketP8CTexture
    inline constexpr Function<0x14c3c0, void(Address packet, Address texture, Address intRect, Address intRect2, int red, int green, int blue, int alpha)> set2DSprite_Core{}; // set2DSprite_Core__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc
    inline constexpr Function<0x14c4f0, void(Address vif1Packet, Address texture)> set2DSprite_End{}; // set2DSprite_End__FP13sceVif1PacketP8CTexture
    inline constexpr Function<0x14c5a0, void(Address packet, Address texture, Address blinkClut)> SetClut{}; // SetClut__FP13sceVif1PacketP8CTextureP1
    inline constexpr Function<0x14c600, Float(Float from, Float frameY, Float fade)> LinerInterpolation{}; // LinerInterpolation__Ffff
    inline constexpr Function<0x14c620, void(Address box, Address point, Address out)> AreaAddPos{}; // AreaAddPos__FPiPiPi
    inline constexpr Function<0x14c690, void(Address vector, Address vector2, Float angle, Address vector3)> RollPos{}; // RollPos__FPfPffPf
    inline constexpr Function<0x14c880, int(Address screenRect, int point2X, int point2Y)> CheckPosInOutForRect{}; // CheckPosInOutForRect__FP4RECTii
    inline constexpr Function<0x14c900, Float(Address screenRect, int point2X, int point2Y)> GetDisPosToRect{}; // GetDisPosToRect__FP4RECTii
    inline constexpr Function<0x14c980, void(Address character2, Address intVector)> GetScrPosFromChar{}; // GetScrPosFromChar__FP10CCharacterPi
    inline constexpr Function<0x14ca10, int(int color)> Color2Clut{}; // Color2Clut__FUi
    inline constexpr Function<0x14ca60, int(int code)> NameRegistCodeJtoE{}; // NameRegistCodeJtoE__Fi
    inline constexpr Function<0x14cb30, int(Address self, int nameRegistCodeJtoE)> ClsMes_GetGaijiW{}; // GetGaijiW__6ClsMesFi
    inline constexpr Function<0x14cbd0, int(Address self, int charaNo)> ClsMes_GetNameLen{}; // GetNameLen__6ClsMesFi
    inline constexpr Function<0x14cc60, int(Address self, int charaNo)> ClsMes_GetNameWidth{}; // GetNameWidth__6ClsMesFi
    inline constexpr Function<0x14cd80, void(Address vif1Packet, Address texture, Address intRect, Address intRect2, int red, int green, int blue, int alpha)> Myset2DSprite{}; // Myset2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc
    inline constexpr Function<0x14cfe0, void(Address self, Address character2, Address character3, Address intVector)> ClsMes_AutoSetSub{}; // AutoSetSub__6ClsMesFP10CCharacterP10CCharacterPi
    inline constexpr Function<0x14d030, void(Address self, Address point2)> ClsMes_AutoSet{}; // AutoSet__6ClsMesFPi
    inline constexpr Function<0x14d660, void(Address self)> ClsMes_AbsFukidashiIn{}; // AbsFukidashiIn__6ClsMesFv
    inline constexpr Function<0x14d7c0, Pointer<ClsMes>(Address self)> ClsMes_construct{}; // __ct__6ClsMesFv
    inline constexpr Function<0x14da00, void(Address self, Address textBuf)> ClsMes_SetBuff{}; // SetBuff__6ClsMesFPs
    inline constexpr Function<0x14da30, void(Address self, Address systemText)> ClsMes_SetBuff_system{}; // SetBuff_system__6ClsMesFPs
    inline constexpr Function<0x14da60, void(Address self, int preset)> ClsMes_Preset{}; // Preset__6ClsMesFi
    inline constexpr Function<0x14dbb0, void(Address self, int balloonKind)> ClsMes_SetMesFukidashi{}; // SetMesFukidashi__6ClsMesFi
    inline constexpr Function<0x14dd90, void(Address self)> ClsMes_Step{}; // Step__6ClsMesFv
    inline constexpr Function<0x14e080, int(Address self)> ClsMes_State{}; // State__6ClsMesFv
    inline constexpr Function<0x14e130, void(Address self)> ClsMes_MyTextureMake_InitAll{}; // MyTextureMake_InitAll__6ClsMesFv
    inline constexpr Function<0x14e170, void(Address self)> ClsMes_GoNextPage{}; // GoNextPage__6ClsMesFv
    inline constexpr Function<0x14e1c0, int(Address self)> ClsMes_MyTextureMake_sub{}; // MyTextureMake_sub__6ClsMesFv
    inline constexpr Function<0x14e380, void(Address self)> ClsMes_MyTextureMake{}; // MyTextureMake__6ClsMesFv
    inline constexpr Function<0x14e580, Pointer<uint16_t>(int charaNo)> SetAndGetNameRegistTbl{}; // SetAndGetNameRegistTbl__Fi
    inline constexpr Function<0x14e700, void(Address self, Address penX, Address penLine)> ClsMes_MakeMesWinTbl_value{}; // MakeMesWinTbl_value__6ClsMesFPiPi
    inline constexpr Function<0x14e930, void(Address self, int number, Address penX, Address penLine)> ClsMes_MakeMesWinTbl_value2{}; // MakeMesWinTbl_value__6ClsMesFiPiPi
    inline constexpr Function<0x14eb70, int(Address self, int code, Address penX, Address penLine)> ClsMes_MakeMesWinTbl_system{}; // MakeMesWinTbl_system__6ClsMesFiPiPi
    inline constexpr Function<0x14eff0, int(Address self, int textVars)> ClsMes_GetMesLen_system{}; // GetMesLen_system__6ClsMesFi
    inline constexpr Function<0x14f320, int(Address self, int textVars)> ClsMes_GetMesWidth_system{}; // GetMesWidth_system__6ClsMesFi
    inline constexpr Function<0x14f4b0, Pointer<uint16_t>(Address self, int mesId)> ClsMes_GetTextLineDataTop{}; // GetTextLineDataTop__6ClsMesFi
    inline constexpr Function<0x14f520, Pointer<uint16_t>(Address self, int textVars)> ClsMes_GetTextLineDataTop_system{}; // GetTextLineDataTop_system__6ClsMesFi
    inline constexpr Function<0x14f590, void(Address self)> ClsMes_InitMesWinTbl{}; // InitMesWinTbl__6ClsMesFv
    inline constexpr Function<0x14f5e0, int(Address self, int code, int system, int offsetX, int offsetY)> ClsMes_SetMesWinTbl{}; // SetMesWinTbl__6ClsMesFiiss
    inline constexpr Function<0x14f780, int(Address self, int extraH, int cellW, Address codes)> ClsMes_CalcSpaceW{}; // CalcSpaceW__6ClsMesFiiPs
    inline constexpr Function<0x14f8d0, int(Address self, int mesId)> ClsMes_MakeMesWinTbl{}; // MakeMesWinTbl__6ClsMesFi
    inline constexpr Function<0x14fd00, void(Address lineChars, Address mesWinSize, Address lineWidth, Address maxWidth, int cellW, int strlen2)> NeedMesWinWH_sub{}; // NeedMesWinWH_sub__FPiPiPiPiii
    inline constexpr Function<0x14fd60, void(Address self, int mesId, Address mesWinSize)> ClsMes_NeedMesWinWH{}; // NeedMesWinWH__6ClsMesFiPi
    inline constexpr Function<0x150410, void(Float low, Float high)> MakeRandTbl{}; // MakeRandTbl__Fff
    inline constexpr Function<0x1504b0, void(Float low, Float high)> MakeRandTbl2{}; // MakeRandTbl2__Fff
    inline constexpr Function<0x150550, int(Address self, int mesId)> ClsMes_MakeMesWin{}; // MakeMesWin__6ClsMesFi
    inline constexpr Function<0x150650, void(Address self, int mesId)> ClsMes_MakeMesTexture{}; // MakeMesTexture__6ClsMesFi
    inline constexpr Function<0x150810, void(Address self, Address packet, Address texture, int x, int y, int w, int h, int x2, int y2, int w2, int h2)> ClsMes_Myset2DSprite_Fuchi{}; // Myset2DSprite_Fuchi__6ClsMesFP13sceVif1PacketP8CTextureiiiiiiii
    inline constexpr Function<0x150bb0, void(Address vif1Packet, int x, int y, int cellW, int cellH, int frameY, int unused, int balloonShape, int blend)> DrawMaru{}; // DrawMaru__FP13sceVif1Packetiiiiiiii
    inline constexpr Function<0x150f50, void(Address self, Address vif1Packet, int arg9)> ClsMes_MakeFukidashi_sub{}; // MakeFukidashi_sub__6ClsMesFP13sceVif1Packeti
    inline constexpr Function<0x151ad0, void(Address self, Address vif1Packet)> ClsMes_MakeFukidashi{}; // MakeFukidashi__6ClsMesFP13sceVif1Packet
    inline constexpr Function<0x152010, void(Address spriteRgba, int red, int green, int blue, int alpha)> SetspRGBA{}; // SetspRGBA__FP6spRGBAiiii
    inline constexpr Function<0x152030, void(Address self, Address texture, int offsetX, int offsetY, int color)> ClsMes_DrawMesWin_sub{}; // DrawMesWin_sub__6ClsMesFP8CTextureiii
    inline constexpr Function<0x152930, void(int x, int y, int width, int height, int openStep, int x2, int y2, Address texture)> MyMenuHelpWinDraw{}; // MyMenuHelpWinDraw__FiiiiiiiP8CTexture
    inline constexpr Function<0x152cb0, void(int x, int y, int w, int h, int innerW, int innerH, int anchorMode, Address out, Address out2)> GetPos_AbsPosSet{}; // GetPos_AbsPosSet__FiiiiiiiPiPi
    inline constexpr Function<0x152ee0, void(Address self, Address texture, int entriesDone, Address intRect, Address intRect2, int language, int shadow)> ClsMes_DrawGaijiFont{}; // DrawGaijiFont__6ClsMesFP8CTextureiRC8CRect<i>RC8CRect<i>ii
    inline constexpr Function<0x153310, void(Address self)> ClsMes_DrawMesWin{}; // DrawMesWin__6ClsMesFv
    inline constexpr Function<0x153f40, int()> check_now_loading{}; // check_now_loading__Fv
    inline constexpr Function<0x153f50, void()> clear_now_loading_vsync_end{}; // clear_now_loading_vsync_end__Fv
    inline constexpr Function<0x153f60, int()> check_now_loading_vsync_end{}; // check_now_loading_vsync_end__Fv
    inline constexpr Function<0x153f70, void()> wait_now_loading_vsync{}; // wait_now_loading_vsync__Fv
    inline constexpr Function<0x153fb0, void()> now_loading_off{}; // now_loading_off__Fv
    inline constexpr Function<0x153fc0, void(int scene)> init_now_loading{}; // init_now_loading__Fi
    inline constexpr Function<0x154320, int(int unused)> VSyncCallBack_Load{}; // VSyncCallBack_Load__Fi
    inline constexpr Function<0x154770, void(Address textureHeader, Address tim2Header, Address texture, int imageAddress, int clutAddress)> LoadTexture4{}; // LoadTexture__FPcPUcP8CTextureii
    inline constexpr Function<0x154950, void(Address tim2Header, Address texture, int imageAddress, int clutAddress)> LoadTexture3{}; // LoadTexture__FP8TM2_headP8CTextureii
    inline constexpr Function<0x154b30, void(Address self, Address seqPool, int seqCount)> CActionSeq_Initialize{}; // Initialize__10CActionSeqFP7ACT_SEQi
    inline constexpr Function<0x154b80, Pointer<CActionSeq>(Address self)> CActionSeq_construct{}; // __ct__10CActionSeqFv
    inline constexpr Function<0x154bc0, void(Address self)> CActionSeq_ClearSeq{}; // ClearSeq__10CActionSeqFv
    inline constexpr Function<0x154c20, Pointer<ActSeq>(Address self)> CActionSeq_GetNextSeq{}; // GetNextSeq__10CActionSeqFv
    inline constexpr Function<0x154c70, void(Address self, Address chara2)> CActionSeq_SyncChara{}; // SyncChara__10CActionSeqFP10CCharacter
    inline constexpr Function<0x154d00, Pointer<ActSeq>(Address self)> CActionSeq_NextMoveSeq{}; // NextMoveSeq__10CActionSeqFv
    inline constexpr Function<0x154d70, Pointer<ActSeq>(Address self)> CActionSeq_NextMotionSeq{}; // NextMotionSeq__10CActionSeqFv
    inline constexpr Function<0x154de0, Pointer<ActSeq>(Address self)> CActionSeq_NextAnimeSeq{}; // NextAnimeSeq__10CActionSeqFv
    inline constexpr Function<0x154e50, void(Address self, Address target, int frames)> CActionSeq_MoveSeq2{}; // MoveSeq__10CActionSeqFPfi
    inline constexpr Function<0x154ee0, void(Address self, Address target, Float speed)> CActionSeq_MoveSeq3{}; // MoveSeq__10CActionSeqFPff
    inline constexpr Function<0x154f90, void(Address self, int frames)> CActionSeq_MoveSeq{}; // MoveSeq__10CActionSeqFi
    inline constexpr Function<0x154fc0, void(Address self, Address target)> CActionSeq_SetPos{}; // SetPos__10CActionSeqFPf
    inline constexpr Function<0x155040, void(Address self, Address target, Float params)> CActionSeq_RotRefSeq{}; // RotRefSeq__10CActionSeqFPff
    inline constexpr Function<0x1550b0, void(Address self, Float params, Float params2)> CActionSeq_RotAngleSeq{}; // RotAngleSeq__10CActionSeqFff
    inline constexpr Function<0x155110, void(Address self, Float params)> CActionSeq_RotMoveSeq{}; // RotMoveSeq__10CActionSeqFf
    inline constexpr Function<0x155160, void(Address self)> CActionSeq_ClearRotSeq{}; // ClearRotSeq__10CActionSeqFv
    inline constexpr Function<0x1551a0, void(Address self)> CActionSeq_WaitRotSeq{}; // WaitRotSeq__10CActionSeqFv
    inline constexpr Function<0x1551e0, void(Address self, Address angles)> CActionSeq_SetRot{}; // SetRot__10CActionSeqFPf
    inline constexpr Function<0x155240, void(Address self, int frames)> CActionSeq_SetDelayRot{}; // SetDelayRot__10CActionSeqFi
    inline constexpr Function<0x155280, void(Address self, int frames)> CActionSeq_MotionTrg{}; // MotionTrg__10CActionSeqFi
    inline constexpr Function<0x1552c0, void(Address self, int frames)> CActionSeq_AnimeTrg{}; // AnimeTrg__10CActionSeqFi
    inline constexpr Function<0x155300, void(Address self, int params, int params2, Float params3, int motionFlags)> CActionSeq_MotionSeq{}; // MotionSeq__10CActionSeqFiifi
    inline constexpr Function<0x155380, void(Address self, int params, int params2, int frames, int params3)> CActionSeq_AnimeSeq{}; // AnimeSeq__10CActionSeqFiiii
    inline constexpr Function<0x155400, int(Address self)> CActionSeq_CheckEnd{}; // CheckEnd__10CActionSeqFv
    inline constexpr Function<0x155470, int(Address actSeq)> DeleteSeq{}; // DeleteSeq__FP7ACT_SEQ
    inline constexpr Function<0x1554a0, void(Address self)> CActionSeq_Play{}; // Play__10CActionSeqFv
    inline constexpr Function<0x155fb0, void(Address self)> CNPCharacter_Step{}; // Step__12CNPCharacterFv
    inline constexpr Function<0x1560f0, void(Address self)> CNPCharacter_ShadowStep{}; // ShadowStep__12CNPCharacterFv
    inline constexpr Function<0x156140, void(Address self)> CNPCharacter_PlaySeq{}; // PlaySeq__12CNPCharacterFv
    inline constexpr Function<0x156350, void(Address self)> CNPCharacter_ClearSeq{}; // ClearSeq__12CNPCharacterFv
    inline constexpr Function<0x1563a0, void(Address self, Address goal, Float speed2)> CNPCharacter_SetSeq{}; // SetSeq__12CNPCharacterFPff
    inline constexpr Function<0x156410, void(Address self, int waitFrames)> CNPCharacter_SetWait{}; // SetWait__12CNPCharacterFi
    inline constexpr Function<0x156450, int(Address self)> CNPCharacter_CheckSeq{}; // CheckSeq__12CNPCharacterFv
    inline constexpr Function<0x156470, Pointer<NpcSeq>(Address self)> CNPCharacter_GetNextSeq{}; // GetNextSeq__12CNPCharacterFv
    inline constexpr Function<0x1564b0, Pointer<NpcSeq>(Address self)> CNPCharacter_GetNowSeq{}; // GetNowSeq__12CNPCharacterFv
    inline constexpr Function<0x1564d0, void(Address self)> CNPCharacter_NextSeq{}; // NextSeq__12CNPCharacterFv
    inline constexpr Function<0x156540, void(Address self)> CNPCharacter_Draw{}; // Draw__12CNPCharacterFv
    inline constexpr Function<0x156620, void(Address self)> CNPCharacter_DrawShadow{}; // DrawShadow__12CNPCharacterFv
    inline constexpr Function<0x156670, int(Address self)> CNPCharacter_CheckDraw{}; // CheckDraw__12CNPCharacterFv
    inline constexpr Function<0x1566d0, int(Address self, Address pos, Address poly)> CNPCharacter_PickUpPoly{}; // PickUpPoly__12CNPCharacterFPfP6CCPoly
    inline constexpr Function<0x156710, int(Address self, Address pos, Address poly)> CCharacter_PickUpPoly{}; // PickUpPoly__10CCharacterFPfP6CCPoly
    inline constexpr Function<0x1569e0, void(Address self)> CNPCharacter_Initialize{}; // Initialize__12CNPCharacterFv
    inline constexpr Function<0x156a70, void(Address self)> CNPCharacter_construct{}; // __ct__12CNPCharacterFv
    inline constexpr Function<0x156b60, void(Address self)> CFakePointLight_construct{}; // __ct__15CFakePointLightFv
    inline constexpr Function<0x156ba0, void(Address self)> CObject_Step{}; // Step__7CObjectFv
    inline constexpr Function<0x156bb0, Float(Address self, Address object)> CObject_GetDistance{}; // GetDistance__7CObjectFR7CObject
    inline constexpr Function<0x156c10, void(Address self, Address object, Address delta)> CObject_GetDir{}; // GetDir__7CObjectFR7CObjectPf
    inline constexpr Function<0x156c80, void(Address self, Float mass)> CObject_SetMass{}; // SetMass__7CObjectFf
    inline constexpr Function<0x156c90, void(Address self, Address vector)> CObject_SetPosition{}; // SetPosition__7CObjectF11CVector3<f>
    inline constexpr Function<0x156cd0, void(Address self, Float x, Float y, Float z)> CObject_SetPosition3{}; // SetPosition__7CObjectFfff
    inline constexpr Function<0x156cf0, void(Address self, Address vector)> CObject_SetVelocity{}; // SetVelocity__7CObjectF11CVector3<f>
    inline constexpr Function<0x156d20, void(Address self, Address vector)> CObject_SetAcceleration{}; // SetAcceleration__7CObjectF11CVector3<f>
    inline constexpr Function<0x156d50, void(Address self, Address vector)> CObject_SetGravity{}; // SetGravity__7CObjectF11CVector3<f>
    inline constexpr Function<0x156d80, void(Address self, Address vector)> CObject_SetMoment{}; // SetMoment__7CObjectF11CVector3<f>
    inline constexpr Function<0x156db0, void(Address self, Address vector)> CObject_SetRotation{}; // SetRotation__7CObjectF11CVector3<f>
    inline constexpr Function<0x156de0, void(Address self, Float x, Float y, Float z)> CObject_SetRotation3{}; // SetRotation__7CObjectFfff
    inline constexpr Function<0x156e00, void(Address self, Address xyz)> CObject_SetRotation2{}; // SetRotation__7CObjectFPf
    inline constexpr Function<0x156e20, void(Address self, Address vector)> CObject_SetRotVelocity{}; // SetRotVelocity__7CObjectF11CVector3<f>
    inline constexpr Function<0x156e50, void(Address self, Address vector)> CObject_SetRotAcceleration{}; // SetRotAcceleration__7CObjectF11CVector3<f>
    inline constexpr Function<0x156e80, Float(Address self)> CObject_GetMass{}; // GetMass__7CObjectFv
    inline constexpr Function<0x156e90, void(Address self, Address out)> CObject_GetPosition{}; // GetPosition__7CObjectFP11CVector3<f>
    inline constexpr Function<0x156eb0, void(Address self, Address out)> CObject_GetVelocity2{}; // GetVelocity__7CObjectFP11CVector3<f>
    inline constexpr Function<0x156ec0, void(Address self, Address out)> CObject_GetAcceleration2{}; // GetAcceleration__7CObjectFP11CVector3<f>
    inline constexpr Function<0x156ed0, void(Address self, Address out)> CObject_GetGravity2{}; // GetGravity__7CObjectFP11CVector3<f>
    inline constexpr Function<0x156ee0, void(Address self, Address out)> CObject_GetMoment2{}; // GetMoment__7CObjectFP11CVector3<f>
    inline constexpr Function<0x156ef0, void(Address self, Address xyz)> CObject_GetRotation2{}; // GetRotation__7CObjectFPf
    inline constexpr Function<0x156f10, void(Address self, Address out)> CObject_GetRotation3{}; // GetRotation__7CObjectFP11CVector3<f>
    inline constexpr Function<0x156f20, void(Address self, Address out)> CObject_GetRotVelocity2{}; // GetRotVelocity__7CObjectFP11CVector3<f>
    inline constexpr Function<0x156f30, void(Address self, Address out)> CObject_GetRotAcceleration2{}; // GetRotAcceleration__7CObjectFP11CVector3<f>
    inline constexpr Function<0x156f40, int(Address self)> CObject_GetVelocity{}; // GetVelocity__7CObjectFv
    inline constexpr Function<0x156f50, int(Address self)> CObject_GetAcceleration{}; // GetAcceleration__7CObjectFv
    inline constexpr Function<0x156f60, int(Address self)> CObject_GetGravity{}; // GetGravity__7CObjectFv
    inline constexpr Function<0x156f70, int(Address self)> CObject_GetMoment{}; // GetMoment__7CObjectFv
    inline constexpr Function<0x156f80, Pointer<FVector>(Address self)> CObject_GetRotation{}; // GetRotation__7CObjectFv
    inline constexpr Function<0x156f90, int(Address self)> CObject_GetRotVelocity{}; // GetRotVelocity__7CObjectFv
    inline constexpr Function<0x156fa0, int(Address self)> CObject_GetRotAcceleration{}; // GetRotAcceleration__7CObjectFv
    inline constexpr Function<0x156fb0, void(Address self, Float x, Float y, Float z)> CObject_SetScale2{}; // SetScale__7CObjectFfff
    inline constexpr Function<0x156fd0, void(Address self, Address xyz)> CObject_SetScale{}; // SetScale__7CObjectFPf
    inline constexpr Function<0x156ff0, void(Address self, Address xyz)> CObject_GetScale{}; // GetScale__7CObjectFPf
    inline constexpr Function<0x157010, void(Address self, Float mass)> CObject_construct2{}; // __ct__7CObjectFf
    inline constexpr Function<0x157050, void(Address self, Float mass)> CObject_Initialize{}; // Initialize__7CObjectFf
    inline constexpr Function<0x1570c0, void(Address self, Address frames, int frame2)> CObjectFrame_SetFrame{}; // SetFrame__12CObjectFrameFP9CFrameVu1i
    inline constexpr Function<0x1570f0, void(Address self, Address frameName, int drawFlags)> CObjectFrame_FrameObjectOnOff{}; // FrameObjectOnOff__12CObjectFrameFPci
    inline constexpr Function<0x157190, void(Address self)> CObjectFrame_Draw{}; // Draw__12CObjectFrameFv
    inline constexpr Function<0x157220, void(Address self, Address lodDistances, int drawFlags, int lod, Address out)> CObjectFrame_DrawLOD{}; // DrawLOD__12CObjectFrameFPfiiPi
    inline constexpr Function<0x157460, void(Address self, Address frames)> CObjectFrame_Initialize{}; // Initialize__12CObjectFrameFP9CFrameVu1
    inline constexpr Function<0x1574f0, Pointer<CFrame>(Address self)> CMapObject_GetCollisionFrame{}; // GetCollisionFrame__10CMapObjectFv
    inline constexpr Function<0x157590, void(Address self, Address frameName, int drawFlags)> CMapObject_FrameObjectOnOff{}; // FrameObjectOnOff__10CMapObjectFPci
    inline constexpr Function<0x1576c0, void(Address self)> CMapObject_Draw{}; // Draw__10CMapObjectFv
    inline constexpr Function<0x157700, void(Address self, Address lodDistances, int drawFlags, int lod, Address out)> CMapObject_DrawLOD{}; // DrawLOD__10CMapObjectFPfiiPi
    inline constexpr Function<0x157760, void(Address self, int calc)> CMapObject_DrawShadow{}; // DrawShadow__10CMapObjectFi
    inline constexpr Function<0x157870, void(Address self)> CMapObject_DrawShade{}; // DrawShade__10CMapObjectFv
    inline constexpr Function<0x157910, void(Address self)> CMapObject_Initialize{}; // Initialize__10CMapObjectFv
    inline constexpr Function<0x157970, Pointer<CMapObject>(Address self)> CMapObject_construct{}; // __ct__10CMapObjectFv
    inline constexpr Function<0x1579e0, void(Address self, Address vector)> CObjectFrame_SetMoment{}; // SetMoment__12CObjectFrameF11CVector3<f>
    inline constexpr Function<0x157a20, void(Address self, Float rotX, Float rotY, Float rotZ)> CObjectFrame_SetRotation2{}; // SetRotation__12CObjectFrameFfff
    inline constexpr Function<0x157a40, void(Address self, Address vector)> CObjectFrame_SetRotation{}; // SetRotation__12CObjectFrameF11CVector3<f>
    inline constexpr Function<0x157a80, void(Address self, Address vector)> CObjectFrame_SetRotVelocity{}; // SetRotVelocity__12CObjectFrameF11CVector3<f>
    inline constexpr Function<0x157ac0, void(Address self, Address vector)> CObjectFrame_SetRotAcceleration{}; // SetRotAcceleration__12CObjectFrameF11CVector3<f>
    inline constexpr Function<0x157b00, void(Address self, Address pos)> CObject_SetPosition2{}; // SetPosition__7CObjectFPf
    inline constexpr Function<0x157b30, Pointer<CSaveData>(Address self)> CSaveData_GetConfigData{}; // GetConfigData__9CSaveDataFv
    inline constexpr Function<0x157b40, Pointer<CMenuCursor>(Address self)> CSaveData_GetMenuCursor{}; // GetMenuCursor__9CSaveDataFv
    inline constexpr Function<0x157b50, int(Address self, int chara2)> CSaveData_GetCharaName{}; // GetCharaName__9CSaveDataFi
    inline constexpr Function<0x157b90, void(Address self, int frames)> CSaveData_AddPlayTime{}; // AddPlayTime__9CSaveDataFi
    inline constexpr Function<0x157bb0, int(Address self)> CSaveData_GetPlayTime{}; // GetPlayTime__9CSaveDataFv
    inline constexpr Function<0x157bc0, void(Address self, Float nowTime)> CSaveData_SetNowTime{}; // SetNowTime__9CSaveDataFf
    inline constexpr Function<0x157bd0, Float(Address self)> CSaveData_GetNowTime{}; // GetNowTime__9CSaveDataFv
    inline constexpr Function<0x157be0, void(Address self, Float hours)> CSaveData_AddNowTime{}; // AddNowTime__9CSaveDataFf
    inline constexpr Function<0x157cc0, void(Address self, int day)> CSaveData_SetDay{}; // SetDay__9CSaveDataFi
    inline constexpr Function<0x157d00, int(Address self)> CSaveData_GetDay{}; // GetDay__9CSaveDataFv
    inline constexpr Function<0x157d10, void(Address self, int days)> CSaveData_AddDay{}; // AddDay__9CSaveDataFi
    inline constexpr Function<0x157d40, void(Address self, int fishFp)> CSaveData_AddFishingPoint{}; // AddFishingPoint__9CSaveDataFi
    inline constexpr Function<0x157d80, void(Address self, int fishingPoints)> CSaveData_SetFishingPoint{}; // SetFishingPoint__9CSaveDataFi
    inline constexpr Function<0x157dc0, void(Address self, int fish, Float size)> CSaveData_SetFishingRank{}; // SetFishingRank__9CSaveDataFif
    inline constexpr Function<0x157f40, int(Address self, int fishRank)> CSaveData_GetFishingRank{}; // GetFishingRank__9CSaveDataFi
    inline constexpr Function<0x157fb0, Pointer<SaveGround>(Address self, int groundNo)> CSaveData_GetGrdData{}; // GetGrdData__9CSaveDataFi
    inline constexpr Function<0x157ff0, Pointer<SavePartInfo>(Address self, int dungeon, int record)> CSaveData_GetEditPartsInfo{}; // GetEditPartsInfo__9CSaveDataFii
    inline constexpr Function<0x158060, Pointer<TownPartsRecord>(Address self, int ground, Address out)> CSaveData_GetParts{}; // GetParts__9CSaveDataFiPi
    inline constexpr Function<0x1580d0, Pointer<SaveGrdNpc>(Address self, int npcNo, int edNowTalkCharaInfoID)> CSaveData_GetGrdNPCData{}; // GetGrdNPCData__9CSaveDataFii
    inline constexpr Function<0x1581a0, int(Address self, int groundNo)> CSaveData_GetElemData{}; // GetElemData__9CSaveDataFi
    inline constexpr Function<0x1581e0, Pointer<CDngStatusData>(Address self)> CSaveData_GetDngStatus{}; // GetDngStatus__9CSaveDataFv
    inline constexpr Function<0x1581f0, Pointer<CStockItem>(Address self)> CSaveData_GetStockItem{}; // GetStockItem__9CSaveDataFv
    inline constexpr Function<0x158200, int(Address self, int gameFlag)> CSaveData_GetGameFlag{}; // GetGameFlag__9CSaveDataFi
    inline constexpr Function<0x158280, void(Address self, int gameFlag, int on)> CSaveData_SetGameFlag{}; // SetGameFlag__9CSaveDataFii
    inline constexpr Function<0x158320, int(Address self, int gameIntFlag)> CSaveData_GetGameIntFlag{}; // GetGameIntFlag__9CSaveDataFi
    inline constexpr Function<0x158360, void(Address self, int gameIntFlag, int gameIntFlags)> CSaveData_SetGameIntFlag{}; // SetGameIntFlag__9CSaveDataFii
    inline constexpr Function<0x1583a0, int(Address self, int mapNo, int mapFlag)> CSaveData_GetMapFlag{}; // GetMapFlag__9CSaveDataFii
    inline constexpr Function<0x158440, void(Address self, int mapNo, int mapFlag, int on)> CSaveData_SetMapFlag{}; // SetMapFlag__9CSaveDataFiii
    inline constexpr Function<0x158500, int(Address self, int mapNo, int mapFlag)> CSaveData_GetMapInitFlag{}; // GetMapInitFlag__9CSaveDataFii
    inline constexpr Function<0x1585a0, void(Address self, int mapNo, int mapFlag, int on)> CSaveData_SetMapInitFlag{}; // SetMapInitFlag__9CSaveDataFiii
    inline constexpr Function<0x158660, int(Address self, int village, int partNo)> CSaveData_AtraPartsGet{}; // AtraPartsGet__9CSaveDataFii
    inline constexpr Function<0x158760, int(Address self, int chara2, int chips)> CSaveData_AtraChipGet{}; // AtraChipGet__9CSaveDataFii
    inline constexpr Function<0x158800, int(Address self, int mapVisit, int visits)> CSaveData_VisitMap{}; // VisitMap__9CSaveDataFii
    inline constexpr Function<0x158870, int(Address self, int dungeonQuest, int stackInt)> CSaveData_QuestDungeon{}; // QuestDungeon__9CSaveDataFii
    inline constexpr Function<0x158940, void(Address self, Address svConfigSys)> CSaveData_ConvertConfig{}; // ConvertConfig__9CSaveDataFP13SV_CONFIG_SYS
    inline constexpr Function<0x158a00, int(Address self, Address svConfigSys)> CSaveData_InvertConfig{}; // InvertConfig__9CSaveDataFP13SV_CONFIG_SYS
    inline constexpr Function<0x158ae0, void(Address self)> CMenuCursor_InitPos{}; // InitPos__11CMenuCursorFv
    inline constexpr Function<0x158b60, void(Address self)> CSaveData_Initialize{}; // Initialize__9CSaveDataFv
    inline constexpr Function<0x158d30, void(Address self)> CSaveData_construct{}; // __ct__9CSaveDataFv
    inline constexpr Function<0x158d80, Pointer<int>(int mapNo, int atraNo)> GetEditAtraData{}; // GetEditAtraData__Fii
    inline constexpr Function<0x158e00, int(int village, int partNo)> GetEditAtraPartsData{}; // GetEditAtraPartsData__Fii
    inline constexpr Function<0x158e80, Pointer<int>(int village, int chip)> GetEditAtraChipData{}; // GetEditAtraChipData__Fii
    inline constexpr Function<0x158eb0, void(Address texture, Address lightPos, int red, int green, int blue)> LensFlare{}; // LensFlare__FP8CTexturePfUcUcUc
    inline constexpr Function<0x1591a0, void()> SndInit{}; // SndInit__Fv
    inline constexpr Function<0x159200, void(int unused, int unused2, int unused3, int unused4)> SndInitialize{}; // SndInitialize__Fiiii
    inline constexpr Function<0x159290, void()> SndExit{}; // SndExit__Fv
    inline constexpr Function<0x159350, void()> SndStep{}; // SndStep__Fv
    inline constexpr Function<0x159390, void()> SndInitSeTable{}; // SndInitSeTable__Fv
    inline constexpr Function<0x159630, void(Address buffer2)> SndSetReadBuffer{}; // SndSetReadBuffer__FPUi
    inline constexpr Function<0x159670, int()> SndSyncBG{}; // SndSyncBG__Fv
    inline constexpr Function<0x1596f0, void(Address camera2)> SndSetCamera{}; // SndSetCamera__FP7CCamera
    inline constexpr Function<0x159740, void(Address position, Address direction)> SndSetCamera2{}; // SndSetCamera__FPfPf
    inline constexpr Function<0x159790, int(int no, Address packFile, Address fileName)> GetBGMFile{}; // GetBGMFile__FiPcPc
    inline constexpr Function<0x159810, void(int no, Address data, Address name)> SetBGMFile{}; // SetBGMFile__FiPUiPc
    inline constexpr Function<0x159930, void()> SndBgmInit{}; // SndBgmInit__Fv
    inline constexpr Function<0x159960, void(int no)> SndBgmLoad{}; // SndBgmLoad__Fi
    inline constexpr Function<0x1599f0, int(int no, Address to, Address done)> SndBgmLoadBG{}; // SndBgmLoadBG__FiPUiPi
    inline constexpr Function<0x159ab0, int()> SndBgmSyncBG{}; // SndBgmSyncBG__Fv
    inline constexpr Function<0x159b30, void(int bgmNo)> SndBgmPlay{}; // SndBgmPlay__Fi
    inline constexpr Function<0x159ba0, void()> SndBgmStop{}; // SndBgmStop__Fv
    inline constexpr Function<0x159c00, void()> SndBgmRePlay{}; // SndBgmRePlay__Fv
    inline constexpr Function<0x159c50, void()> SndBgmFadeOutStop{}; // SndBgmFadeOutStop__Fv
    inline constexpr Function<0x159d00, int()> SndBgmCheck{}; // SndBgmCheck__Fv
    inline constexpr Function<0x159d10, int()> SndGetBgmNo{}; // SndGetBgmNo__Fv
    inline constexpr Function<0x159d20, void(int vol)> SndSetBgmVol{}; // SndSetBgmVol__Fi
    inline constexpr Function<0x159d90, void(Float music)> SndSetBgmVolf{}; // SndSetBgmVolf__Ff
    inline constexpr Function<0x159de0, int()> SndGetBgmVol{}; // SndGetBgmVol__Fv
    inline constexpr Function<0x159df0, int()> SndGetDefaultBgmVol{}; // SndGetDefaultBgmVol__Fv
    inline constexpr Function<0x159e40, void(int frames, int to, int from)> SndBgmFadeIn{}; // SndBgmFadeIn__Fiii
    inline constexpr Function<0x159f10, void(int frames, int to)> SndBgmFadeOut{}; // SndBgmFadeOut__Fii
    inline constexpr Function<0x159f90, void()> SndBgmFadeInOut{}; // SndBgmFadeInOut__Fv
    inline constexpr Function<0x15a090, int()> SndCheckFade{}; // SndCheckFade__Fv
    inline constexpr Function<0x15a0b0, int(int se)> GetSeInfo{}; // GetSeInfo__Fi
    inline constexpr Function<0x15a200, int(int se)> GetPortNo{}; // GetPortNo__Fi
    inline constexpr Function<0x15a240, int(int no, Address packFile, Address fileName)> GetSoundFile{}; // GetSoundFile__FiPcPc
    inline constexpr Function<0x15a2c0, void(int no, Address pack, Address name)> SetSoundFile{}; // SetSoundFile__FiPUiPc
    inline constexpr Function<0x15a440, int()> SndGetNowSetNo{}; // SndGetNowSetNo__Fv
    inline constexpr Function<0x15a450, int()> SndStopAllSe{}; // SndStopAllSe__Fv
    inline constexpr Function<0x15a4f0, void(int no)> SndSoundLoad{}; // SndSoundLoad__Fi
    inline constexpr Function<0x15a580, int(int sndSetBgNo, Address sndSetBgTo, Address size)> SndSoundLoadBG{}; // SndSoundLoadBG__FiPUiPi
    inline constexpr Function<0x15a630, int()> SndSoundSyncBG{}; // SndSoundSyncBG__Fv
    inline constexpr Function<0x15a6b0, void(int se, int vol, int pan)> SndSePlay{}; // SndSePlay__Fiii
    inline constexpr Function<0x15a760, void(int se, Float volume, Float pan, int a3)> SndSePlay2{}; // SndSePlay__Fiffi
    inline constexpr Function<0x15a820, void(int se, Address soundPos, Float x, Float soundFar)> SndSePlay3{}; // SndSePlay__FiPfff
    inline constexpr Function<0x15a8b0, void(int se, int pan)> SndSeStop{}; // SndSeStop__Fii
    inline constexpr Function<0x15a900, void(int se, int seNo, int volume)> SndSetSeVol{}; // SndSetSeVol__Fiii
    inline constexpr Function<0x15a970, int(int se, Float volume)> SndGetVolf{}; // SndGetVolf__Fif
    inline constexpr Function<0x15aa30, int(Float pan)> SndGetPanf{}; // SndGetPanf__Ff
    inline constexpr Function<0x15aab0, void(int se, Float volume, int pan)> SndSetSeVolf{}; // SndSetSeVolf__Fifi
    inline constexpr Function<0x15ab10, Pointer<uint8_t>(int se, Float pan, int volume)> SndSetSePanf{}; // SndSetSePanf__Fifi
    inline constexpr Function<0x15ab90, void(int footSoundId, int foot, Address soundPos)> SndPlayFootSound{}; // SndPlayFootSound__FiiPf
    inline constexpr Function<0x15ac00, void(Address volume, Address out, Address soundPos, Float x, Float soundFar)> SndGetVolPan{}; // SndGetVolPan__FPfPfPfff
    inline constexpr Function<0x15ae00, void(Address seSequence2)> InitSeSeq{}; // InitSeSeq__FP10SND_SE_SEQ
    inline constexpr Function<0x15ae10, Pointer<uint16_t>(Address out, int seNo, int pan)> GetSeSeq{}; // GetSeSeq__FPiii
    inline constexpr Function<0x15aed0, void()> SndSeSeqInit{}; // SndSeSeqInit__Fv
    inline constexpr Function<0x15af20, void(int seNo, int loopLength, int pan)> SndSeSeqPlayStop{}; // SndSeSeqPlayStop__Fiii
    inline constexpr Function<0x15afa0, void()> SndSeSeqStep{}; // SndSeSeqStep__Fv
    inline constexpr Function<0x15b060, void()> SndSeSeqAllStop{}; // SndSeSeqAllStop__Fv
    inline constexpr Function<0x15b0f0, void()> SndAmbientInit{}; // SndAmbientInit__Fv
    inline constexpr Function<0x15b110, void(int no)> SndAmbientPlay{}; // SndAmbientPlay__Fi
    inline constexpr Function<0x15b190, void()> SndAmbientStop{}; // SndAmbientStop__Fv
    inline constexpr Function<0x15b1e0, void(int vol)> SndAmbientSetVol{}; // SndAmbientSetVol__Fi
    inline constexpr Function<0x15b240, void(Float scale)> SndAmbientSetVolf{}; // SndAmbientSetVolf__Ff
    inline constexpr Function<0x15b2a0, int()> SndGetAmbientDefaultVol{}; // SndGetAmbientDefaultVol__Fv
    inline constexpr Function<0x15b310, int(int sndVoiceBgNo, Address packFile, Address fileName)> GetVoiceFile{}; // GetVoiceFile__FiPcPc
    inline constexpr Function<0x15b390, void(int sndVoiceNo, Address sndReadBuffer, Address fileName)> SetVoiceFile{}; // SetVoiceFile__FiPUiPc
    inline constexpr Function<0x15b3f0, int(int sndVoiceNo)> SndVoiceLoad{}; // SndVoiceLoad__Fi
    inline constexpr Function<0x15b480, int(int sndVoiceBgNo, Address sndVoiceBgTo, Address size)> SndVoiceLoadBG{}; // SndVoiceLoadBG__FiPUiPi
    inline constexpr Function<0x15b530, int()> SndVoiceSyncBG{}; // SndVoiceSyncBG__Fv
    inline constexpr Function<0x15b5b0, Pointer<SeTableEntry>(int spSeNo)> GetSPInfo{}; // GetSPInfo__Fi
    inline constexpr Function<0x15b5f0, int(int sndSPSeBgNo, Address packFile, Address fileName)> GetSPSeFile{}; // GetSPSeFile__FiPcPc
    inline constexpr Function<0x15b670, void(int sndSPSeNo, Address sndReadBuffer, Address fileName)> SetSPSeFile{}; // SetSPSeFile__FiPUiPc
    inline constexpr Function<0x15b6d0, void(int sndSPSeNo)> SndSPSeLoad{}; // SndSPSeLoad__Fi
    inline constexpr Function<0x15b760, void(int sndSPSeBgNo, Address sndSPSeBgTo, Address size)> SndSPSeLoadBG{}; // SndSPSeLoadBG__FiPUiPi
    inline constexpr Function<0x15b800, int()> SndSPSeSyncBG{}; // SndSPSeSyncBG__Fv
    inline constexpr Function<0x15b880, Pointer<SeTableEntry>(int spSeNo, int volume)> SndSPSePlay{}; // SndSPSePlay__Fii
    inline constexpr Function<0x15b900, void(int spSeNo)> SndSPSeStop{}; // SndSPSeStop__Fi
    inline constexpr Function<0x15b950, void(int spSeNo, Float volume)> SndSetSPSeVolf{}; // SndSetSPSeVolf__Fif
    inline constexpr Function<0x15ba00, void(int spSeNo, Float pan)> SndSetSPSePanf{}; // SndSetSPSePanf__Fif
    inline constexpr Function<0x15bab0, void(Address info, Address text, int size)> LoadSoundInfo{}; // LoadSoundInfo__FP8SND_INFOPci
    inline constexpr Function<0x15bbb0, void(Address args)> CommandREVERBE{}; // CommandREVERBE__FPPv
    inline constexpr Function<0x15bbe0, void(Address args)> CommandTABLE{}; // CommandTABLE__FPPv
    inline constexpr Function<0x15bc10, void(int on)> setbilinear{}; // setbilinear__Fi
    inline constexpr Function<0x15bc20, int(Address vif1Packet, Address gsAlphaReg)> setAlphaFlag{}; // setAlphaFlag__FP13sceVif1PacketP10sceGsAlpha
    inline constexpr Function<0x15bd00, void(Address vif1Packet, Address texture, Address intRect, int texU, int texV)> set2DSprite2{}; // set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>ii
    inline constexpr Function<0x15c000, void(Address vif1Packet, Address texture, Address intRect, Address intRect2)> set2DSprite{}; // set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>
    inline constexpr Function<0x15c310, void(Address vif1Packet, Address texture, Address intRect, Address intRect2, int alpha)> set2DSprite3{}; // set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>Uc
    inline constexpr Function<0x15c630, void(Address vif1Packet, Address texture, Address intRect, Address intRect2, int cellValue, int cellValue2, int blue, int alpha)> set2DSprite6{}; // set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>UcUcUcUc
    inline constexpr Function<0x15c980, void(Address vif1Packet, Address texture, Address intRect, Address intRect2, Address spriteRgba, Address spriteRgba2, Address spriteRgba3, Address spriteRgba4, int strip)> set2DSprite7{}; // set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBAi
    inline constexpr Function<0x15d1b0, void(Address vif1Packet, Address intVector, Address intVector2, Address intVector3, Address intVector4, Address spriteRgba, Address spriteRgba2, Address spriteRgba3, Address spriteRgba4)> set3DColSprite{}; // set3DColSprite__FP13sceVif1PacketPiPiPiPiP6spRGBAP6spRGBAP6spRGBAP6spRGBA
    inline constexpr Function<0x15d470, void(Address vif1Packet, Address texture, Address intRect, Address intVector, Address intVector2, Address intVector3, Address intVector4, int alpha)> set3DSprite2{}; // set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiUc
    inline constexpr Function<0x15d4b0, void(Address vif1Packet, Address texture, Address intRect, Address intVector, Address intVector2, Address intVector3, Address intVector4, Address spriteRgba)> set3DSprite3{}; // set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiP6spRGBA
    inline constexpr Function<0x15d790, void(Address vif1Packet, Address texture, Address intRect, Address intVector, Address intVector2, Address spriteRgba)> set3DSprite{}; // set3DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiP6spRGBA
    inline constexpr Function<0x15d9a0, void(Address vif1Packet, Address texture, Address intRect, Address cornerA, Address cornerB, Address cornerC, Address cornerD, int alpha)> set3DSpriteFog2{}; // set3DSpriteFog__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiPiPiUc
    inline constexpr Function<0x15dca0, void(Address vif1Packet, Address texture, Address intRect, Address cornerA, Address cornerB, Address spriteRgba)> set3DSpriteFog{}; // set3DSpriteFog__FP13sceVif1PacketP8CTextureRC8CRect<i>PiPiP6spRGBA
    inline constexpr Function<0x15ded0, void(Address vif1Packet, Address intVector, Address intVector2, Address intVector3, Address intVector4, int red, int green, int blue, int alpha)> setColSprite{}; // setColSprite__FP13sceVif1PacketPiPiPiPiUcUcUcUc
    inline constexpr Function<0x15e120, void(Address vif1Packet, Address intRect, Address spriteRgba, Address spriteRgba2, Address spriteRgba3, Address spriteRgba4)> set2DSpriteC4{}; // set2DSpriteC4__FP13sceVif1PacketRC8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA
    inline constexpr Function<0x15e540, void(Address vif1Packet, Address texture, Address intRect, Address intRect2, int centerX, int centerY, Float titleSpin)> set2DSprite5{}; // set2DSprite__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iif
    inline constexpr Function<0x15ead0, void(Address vif1Packet, Address texture, Address intRect, Address intRect2, int pivotX, int pivotY, Float angle2, int red, int green, int blue, int alpha)> set2DSpriteRot2{}; // set2DSpriteRot__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iifUcUcUcUc
    inline constexpr Function<0x15f090, void(Address vif1Packet, Address texture, Address screenRect, Address screenRect2, int alpha)> set2DSprite4{}; // set2DSprite__FP13sceVif1PacketP8CTextureP4RECTP4RECTUc
    inline constexpr Function<0x15f100, int(Address self)> CScriptInterpreter_GetNextTAG{}; // GetNextTAG__18CScriptInterpreterFv
    inline constexpr Function<0x15f250, void(Address self, Address tags, int tagCount)> CScriptInterpreter_SetTAG{}; // SetTAG__18CScriptInterpreterFP9TAG_PARAMi
    inline constexpr Function<0x15f260, void(Address self, Address functions, int functionCount)> CScriptInterpreter_SetFunction{}; // SetFunction__18CScriptInterpreterFP14SPI_FUNC_PARAMi
    inline constexpr Function<0x15f270, void(Address self, Address script, int scriptSize)> CScriptInterpreter_SetScript{}; // SetScript__18CScriptInterpreterFPci
    inline constexpr Function<0x15f2b0, void(Address self)> CScriptInterpreter_construct{}; // __ct__18CScriptInterpreterFv
    inline constexpr Function<0x15f2f0, int(Address self)> CScriptInterpreter_ControlCode{}; // ControlCode__18CScriptInterpreterFv
    inline constexpr Function<0x15f470, int(Address self, Address out)> CScriptInterpreter_CallFunction{}; // CallFunction__18CScriptInterpreterFPi
    inline constexpr Function<0x15f790, int(Address self, Address argKinds)> CScriptInterpreter_GetArg{}; // GetArg__18CScriptInterpreterFPi
    inline constexpr Function<0x15fb80, int(Address self, Address out)> CScriptInterpreter_SearchCommand{}; // SearchCommand__18CScriptInterpreterFPi
    inline constexpr Function<0x15fd30, int(Address inputText)> SkipSpace3{}; // SkipSpace__FR9input_str
    inline constexpr Function<0x15fdd0, int(int c)> CheckChar3{}; // CheckChar__Fc
    inline constexpr Function<0x15fe30, void(Address inputText)> PreProcess2{}; // PreProcess__FR9input_str
    inline constexpr Function<0x15ff50, void()> InitSystemMes{}; // InitSystemMes__Fv
    inline constexpr Function<0x1600d0, void()> ClearSystemMes{}; // ClearSystemMes__Fv
    inline constexpr Function<0x160110, int()> SystemMesCheck{}; // SystemMesCheck__Fv
    inline constexpr Function<0x160120, void()> SystemMesStep{}; // SystemMesStep__Fv
    inline constexpr Function<0x1601e0, void()> SystemMesDraw{}; // SystemMesDraw__Fv
    inline constexpr Function<0x160290, void(int item, int btItemCount, int frames, int wait)> ItemGetMes{}; // ItemGetMes__Fiiii
    inline constexpr Function<0x1603d0, void(int chara2, int btAtraShortMes, int frames)> AtraGetMes{}; // AtraGetMes__Fiii
    inline constexpr Function<0x160440, void(int mesNo, int frames)> TecGetMes{}; // TecGetMes__Fii
    inline constexpr Function<0x160490, void(int edAddMaxItem, int frames)> MaxUpMes{}; // MaxUpMes__Fii
    inline constexpr Function<0x1604e0, void(int chara2, int frames)> DeadMes{}; // DeadMes__Fii
    inline constexpr Function<0x160550, void(int frames)> AllDeadMes{}; // AllDeadMes__Fi
    inline constexpr Function<0x160590, void(int chara2, int frames)> NotGetAtraMes{}; // NotGetAtraMes__Fii
    inline constexpr Function<0x160600, void(int edCheckGetItem)> DontGetItemMes{}; // DontGetItemMes__Fi
    inline constexpr Function<0x160650, void(int message, int frames, int pos, int wait, Address a, Address b)> SetSystemMes{}; // SetSystemMes__FiiiiPiPi
    inline constexpr Function<0x160750, void(Address matrix, Address in)> pretest{}; // pretest__FPA4_fPf
    inline constexpr Function<0x160770, void(Address outA, Address outB)> Trans_AddCell{}; // Trans_AddCell__FPfPf
    inline constexpr Function<0x1607a0, void(Address self, Float ripple, Float damping, Float heightScale, Float slopeScale)> CWater_SetParam{}; // SetParam__6CWaterFffff
    inline constexpr Function<0x1607c0, void(Address self, int red, int green, int blue, int alpha)> CWater_SetColor{}; // SetColor__6CWaterFUcUcUcUc
    inline constexpr Function<0x1607e0, int(Address self, Address visualVuData, Address mgRenderInfo)> CWater_CreateVUData{}; // CreateVUData__6CWaterFPUiP10RenderInfo
    inline constexpr Function<0x160f20, void(Address self, Address out, Address packet, Address unused)> CWater_DrawVu1{}; // DrawVu1__6CWaterFP10RenderInfoP13sceVif1PacketP1
    inline constexpr Function<0x161100, int(Address self)> CWater_CheckClip{}; // CheckClip__6CWaterFv
    inline constexpr Function<0x1611d0, void(Address self)> CWater_Hamon{}; // Hamon__6CWaterFv
    inline constexpr Function<0x1612e0, void(Address self, Address cornerA, Address cornerB, Address cornerC, Address cornerD)> CWater_SetVertex{}; // SetVertex__6CWaterFPfPfPfPf
    inline constexpr Function<0x161370, void(Address self, int row, int column, Float force)> CWater_Shake{}; // Shake__6CWaterFiif
    inline constexpr Function<0x161410, void(Address self, int rows, int columns, Address dataAlloc)> CWater_SetSize{}; // SetSize__6CWaterFiiP14CDataAlloc2<1>
    inline constexpr Function<0x1615c0, void(Address self)> CWater_construct{}; // __ct__6CWaterFv
    inline constexpr Function<0x161650, void(Address self)> CFireOmni_construct{}; // __ct__9CFireOmniFv
    inline constexpr Function<0x1616f0, void(Address self)> CFireOmni_FireStep{}; // FireStep__9CFireOmniFv
    inline constexpr Function<0x1617c0, void(Address self)> CFireOmni_FireCreate{}; // FireCreate__9CFireOmniFv
    inline constexpr Function<0x161aa0, void(Address self, Address texture0, Address texture1)> CFireOmni_SetTexture{}; // SetTexture__9CFireOmniFP8CTextureP8CTexture
    inline constexpr Function<0x161ac0, void(Address self, int unused, int unused2, Address camera2, Address unused3, Float size, int pointKind, Float scale)> CFireOmni_DrawFire{}; // DrawFire__9CFireOmniFiiP7CCameraPffif
    inline constexpr Function<0x162280, void(Address self)> CFireOmni_RasterStep{}; // RasterStep__9CFireOmniFv
    inline constexpr Function<0x162310, void(Address self)> CFireOmni_DrawRaster{}; // DrawRaster__9CFireOmniFv
    inline constexpr Function<0x162580, void(Address vif1Packet, int bufferAddress, int bufferWidth, int format, Address texture, Address intRect, Address intRect2, Address texture2, Address intRect3, Address intRect4)> blendTextuer{}; // blendTextuer__FP13sceVif1PacketiiiP8CTextureRC8CRect<i>RC8CRect<i>P8CTextureRC8CRect<i>RC8CRect<i>
    inline constexpr Function<0x162cc0, void(int stepCount, Float amplitude)> initBlendCnt{}; // initBlendCnt__Fif
    inline constexpr Function<0x162d80, void(Address vif1Packet, int bufferAddress, int bufferWidth, int format, Address intRect, Address texture, Address intRect2, Address intRect3, Float zoom, Float rasterPhase)> blendTextuerTest{}; // blendTextuerTest__FP13sceVif1PacketiiiRC8CRect<i>P8CTextureRC8CRect<i>RC8CRect<i>ff
    inline constexpr Function<0x163470, void(Address self, int lit)> CRunEffect_Lighting{}; // Lighting__10CRunEffectFi
    inline constexpr Function<0x163480, void(Address self)> CRunEffect_Draw{}; // Draw__10CRunEffectFv
    inline constexpr Function<0x1638f0, void(Address self, Address vector)> CRunEffect_Set{}; // Set__10CRunEffectFPf
    inline constexpr Function<0x163980, void(Address self)> CRunEffect_Step{}; // Step__10CRunEffectFv
    inline constexpr Function<0x1639f0, Pointer<CRunEffect>(Address self)> CRunEffect_construct{}; // __ct__10CRunEffectFv
    inline constexpr Function<0x163a30, void(Address self)> CCandleEffect_Initialize{}; // Initialize__13CCandleEffectFv
    inline constexpr Function<0x163a60, Pointer<CCandleEffect>(Address self)> CCandleEffect_construct{}; // __ct__13CCandleEffectFv
    inline constexpr Function<0x163a90, void(Address self, Address texture)> CCandleEffect_SetTexture{}; // SetTexture__13CCandleEffectFP8CTexture
    inline constexpr Function<0x163aa0, void(Address self, Float scaleX, Float scaleY)> CCandleEffect_SetScale{}; // SetScale__13CCandleEffectFff
    inline constexpr Function<0x163ab0, void(Address self, Address pos)> CCandleEffect_SetPosition{}; // SetPosition__13CCandleEffectFPf
    inline constexpr Function<0x163ae0, void(Address self)> CCandleEffect_Step{}; // Step__13CCandleEffectFv
    inline constexpr Function<0x163b20, void(Address self)> CCandleEffect_Draw{}; // Draw__13CCandleEffectFv
    inline constexpr Function<0x163d20, void(Address self)> C3DSprite_Draw{}; // Draw__9C3DSpriteFv
    inline constexpr Function<0x163e90, void(Address self)> C3DSprite_Initialize{}; // Initialize__9C3DSpriteFv
    inline constexpr Function<0x163ee0, void(Address self, Address effectParam)> CEffect_SetEffect{}; // SetEffect__7CEffectFP12CEffectParam
    inline constexpr Function<0x1640c0, void(Address self, int unused)> CEffect_Step{}; // Step__7CEffectFi
    inline constexpr Function<0x164340, void(Address self)> CEffect_Draw{}; // Draw__7CEffectFv
    inline constexpr Function<0x164770, int(Address self)> CEffectParam_Initialize{}; // Initialize__12CEffectParamFv
    inline constexpr Function<0x164870, void(Address self)> CEffect_Initialize{}; // Initialize__7CEffectFv
    inline constexpr Function<0x164980, int(Address self, Address effectParam)> CEffectGroup_EnterEffect{}; // EnterEffect__12CEffectGroupFP12CEffectParam
    inline constexpr Function<0x1649f0, void(Address self, int unused)> CEffectGroup_Step{}; // Step__12CEffectGroupFi
    inline constexpr Function<0x164a60, void(Address self)> CEffectGroup_Draw{}; // Draw__12CEffectGroupFv
    inline constexpr Function<0x164ac0, void(Address self)> CEffectGroup_Clear{}; // Clear__12CEffectGroupFv
    inline constexpr Function<0x164b20, void(Address self, Address effects, int count2)> CEffectGroup_Initialize{}; // Initialize__12CEffectGroupFP7CEffecti
    inline constexpr Function<0x164b30, void(Address position)> EffectMacroStep{}; // EffectMacroStep__FPf
    inline constexpr Function<0x164bd0, void(Address group, Address pos, Float size, int every)> EffectSmoke{}; // EffectSmoke__FP12CEffectGroupPffi
    inline constexpr Function<0x164f20, void(Address group, Address pos, Address dir, int every, int phase)> EffectWaterSpray{}; // EffectWaterSpray__FP12CEffectGroupPfPfii
    inline constexpr Function<0x1651c0, void(Address group, Address pos, Float size)> EffectHamon{}; // EffectHamon__FP12CEffectGroupPff
    inline constexpr Function<0x1652c0, int(Address depths, int r5, int focusPoint, int level)> DepthOfField{}; // DepthOfField__FPfiii
    inline constexpr Function<0x165c90, void(Address self)> OBJ_ANIME_SEQ_Initialize{}; // Initialize__13OBJ_ANIME_SEQFv
    inline constexpr Function<0x165cb0, Pointer<ObjAnimeSeq>(Address self)> OBJ_ANIME_SEQ_construct{}; // __ct__13OBJ_ANIME_SEQFv
    inline constexpr Function<0x165ce0, void()> ObjAnimeAllStop{}; // ObjAnimeAllStop__Fv
    inline constexpr Function<0x165cf0, void()> ObjAnimeAllStart{}; // ObjAnimeAllStart__Fv
    inline constexpr Function<0x165d00, int(Address frames, Address objAnimeSeq)> InitObjAnime{}; // InitObjAnime__FP6CFrameP13OBJ_ANIME_SEQ
    inline constexpr Function<0x165dd0, void(Address frame2, Address objAnimeSeq)> InitObjAnime2{}; // InitObjAnime__FPP6CFrameP13OBJ_ANIME_SEQ
    inline constexpr Function<0x165ed0, void(Address frame3, int frameCount, Address objAnimeSeq)> InitObjAnime3{}; // InitObjAnime__FPP6CFrameiP13OBJ_ANIME_SEQ
    inline constexpr Function<0x166010, int(Address frames, int frameCount, Address editPartFunction, Address objAnimeSeq)> InitObjAnime4{}; // InitObjAnime__FPP6CFrameiP16EPARTS_FUNC_DATAP13OBJ_ANIME_SEQ
    inline constexpr Function<0x166170, int(Float now, Float end, Float speed2)> end_check{}; // end_check__Ffff
    inline constexpr Function<0x1661e0, void(Address seq)> ObjAnimePlay{}; // ObjAnimePlay__FP13OBJ_ANIME_SEQ
    inline constexpr Function<0x166970, void(Address frame2, Address editEffectInfo)> InitEditEffect{}; // InitEditEffect__FP6CFrameP16EDIT_EFFECT_INFO
    inline constexpr Function<0x1669d0, int(Address frame2, Address editPartFunction, Address editEffectInfo)> InitEditEffect2{}; // InitEditEffect__FP6CFrameP16EPARTS_FUNC_DATAP16EDIT_EFFECT_INFO
    inline constexpr Function<0x166bb0, int(Address info, Float now)> CheckEditEffect{}; // CheckEditEffect__FP16EDIT_EFFECT_INFOf
    inline constexpr Function<0x166d10, void()> EditEffectStep{}; // EditEffectStep__Fv
    inline constexpr Function<0x166de0, void()> EditEffectStep2{}; // EditEffectStep2__Fv
    inline constexpr Function<0x166e10, void(Address editEffectInfo, Address camera2, Address group)> DrawEditEffect{}; // DrawEditEffect__FP16EDIT_EFFECT_INFOP7CCameraP12CEffectGroup
    inline constexpr Function<0x167060, void(Address self, Address texture)> CTextureTexAnime_Copy{}; // Copy__16CTextureTexAnimeFP8CTexture
    inline constexpr Function<0x1670a0, Pointer<CTexAnimeData>(Address self)> CTexAnimeData_construct{}; // __ct__13CTexAnimeDataFv
    inline constexpr Function<0x1670d0, void(Address self)> CTexAnimeData_Initialize{}; // Initialize__13CTexAnimeDataFv
    inline constexpr Function<0x167170, void(Address self, int dstGroup)> CTextureAnime_TexAnime{}; // TexAnime__13CTextureAnimeFi
    inline constexpr Function<0x167820, void(Address self, Address animeData, int animeDataCount)> CTextureAnime_Initialize{}; // Initialize__13CTextureAnimeFP13CTexAnimeDatai
    inline constexpr Function<0x167870, void(Address self, Address texAnimeData, int animeDataCount)> CTextureAnime_construct2{}; // __ct__13CTextureAnimeFP13CTexAnimeDatai
    inline constexpr Function<0x1678a0, Pointer<uint16_t>(Address self)> CTextureAnime_NewTexAnimeData{}; // NewTexAnimeData__13CTextureAnimeFv
    inline constexpr Function<0x167900, Pointer<uint16_t>(Address self, int group)> CTextureAnime_NewTexAnimeGroupData{}; // NewTexAnimeGroupData__13CTextureAnimeFi
    inline constexpr Function<0x1679e0, int(Address self, Address texAnimeData)> CTextureAnime_EnterTexAnime{}; // EnterTexAnime__13CTextureAnimeFP13CTexAnimeData
    inline constexpr Function<0x167ae0, void(Address self)> CTextureAnime_DisableAll{}; // DisableAll__13CTextureAnimeFv
    inline constexpr Function<0x167b40, void(Address self, int animeNo)> CTextureAnime_Enable{}; // Enable__13CTextureAnimeFi
    inline constexpr Function<0x167b80, void(Address self, int frame2)> CTextureAnime_Disable{}; // Disable__13CTextureAnimeFi
    inline constexpr Function<0x167bc0, void(Address self, Address text, int size)> CTextureAnime_LoadCFGFile{}; // LoadCFGFile__13CTextureAnimeFPci
    inline constexpr Function<0x167c80, void(Address args)> CommandTEX_ANIME{}; // CommandTEX_ANIME__FPPv
    inline constexpr Function<0x167ce0, void(Address args)> CommandTEX_ANIME_DATA{}; // CommandTEX_ANIME_DATA__FPPv
    inline constexpr Function<0x167e60, void(Address args)> CommandTEX_ANIME_DATA2{}; // CommandTEX_ANIME_DATA2__FPPv
    inline constexpr Function<0x167fa0, void(Address args)> CommandTEX_SCROLL_DATA{}; // CommandTEX_SCROLL_DATA__FPPv
    inline constexpr Function<0x1680f0, void(Address unused)> CommandTEX_ANIME_END{}; // CommandTEX_ANIME_END__FPPv
    inline constexpr Function<0x168100, void()> EBInitialize{}; // EBInitialize__Fv
    inline constexpr Function<0x168110, void(Float scale)> EBInit{}; // EBInit__Ff
    inline constexpr Function<0x1681f0, void(int fade, int load)> EBFinishSound{}; // EBFinishSound__Fii
    inline constexpr Function<0x168200, void()> EBInitIntro{}; // EBInitIntro__Fv
    inline constexpr Function<0x1682b0, void(Address who, Address motions)> EBSetMotion{}; // EBSetMotion__FP10CCharacterPi
    inline constexpr Function<0x168420, void(int on)> EBDebug{}; // EBDebug__Fi
    inline constexpr Function<0x168430, void(Float time, int button, int kind)> EBSetKey{}; // EBSetKey__Ffii
    inline constexpr Function<0x168560, void()> EBExit{}; // EBExit__Fv
    inline constexpr Function<0x1685c0, int()> EBIntroLoop{}; // EBIntroLoop__Fv
    inline constexpr Function<0x168690, int()> EBLoop{}; // EBLoop__Fv
    inline constexpr Function<0x168b80, void()> EBDraw{}; // EBDraw__Fv
    inline constexpr Function<0x1690e0, void(int button, int x, int y, Float scale, int ahead)> DrawButton{}; // DrawButton__Fiiifi
    inline constexpr Function<0x169340, void(int x, int y, int u, int v, Float scale)> DrawButtonSub{}; // DrawButtonSub__Fiiiif
    inline constexpr Function<0x169420, void()> init_draw_ok{}; // init_draw_ok__Fv
    inline constexpr Function<0x169440, void(int what, int button)> set_draw_ok{}; // set_draw_ok__Fii
    inline constexpr Function<0x169460, void()> draw_ok_loop{}; // draw_ok_loop__Fv
    inline constexpr Function<0x169490, void(int x)> draw_ok{}; // draw_ok__Fi
    inline constexpr Function<0x169730, Float(int button)> button_scale{}; // button_scale__Fi
    inline constexpr Function<0x1697c0, int(int buttons)> check_key_mode{}; // check_key_mode__Fi
    inline constexpr Function<0x1697f0, void(int mask)> EdSetKeyMode{}; // EdSetKeyMode__Fi
    inline constexpr Function<0x169800, Float(int buttons)> EdGetRXf{}; // EdGetRXf__Fi
    inline constexpr Function<0x169850, Float(int buttons)> EdGetRYf{}; // EdGetRYf__Fi
    inline constexpr Function<0x1698a0, Float(int buttons)> EdGetLXf{}; // EdGetLXf__Fi
    inline constexpr Function<0x1698f0, Float(int buttons)> EdGetLYf{}; // EdGetLYf__Fi
    inline constexpr Function<0x169940, int(int buttons, int buttons2)> EdPadOn{}; // EdPadOn__Fii
    inline constexpr Function<0x169990, int(int pad, int button)> EdPadDown{}; // EdPadDown__Fii
    inline constexpr Function<0x1699e0, int()> keylock{}; // keylock__Fv
    inline constexpr Function<0x1699f0, Float()> GetRXf{}; // GetRXf__Fv
    inline constexpr Function<0x169a30, Float()> GetRYf{}; // GetRYf__Fv
    inline constexpr Function<0x169a70, Float()> GetLXf{}; // GetLXf__Fv
    inline constexpr Function<0x169ab0, Float()> GetLYf{}; // GetLYf__Fv
    inline constexpr Function<0x169af0, int(int buttons)> PadOn{}; // PadOn__Fi
    inline constexpr Function<0x169b30, int(int pad)> PadDown{}; // PadDown__Fi
    inline constexpr Function<0x169b70, void(Address cameraFollow, Address polys, Address hitPoint, Float distVector, Float distVector2)> CameraAutoMove{}; // CameraAutoMove__FP13CCameraFollowP6CCPolyPfff
    inline constexpr Function<0x169d80, void()> EdViewModeOff{}; // EdViewModeOff__Fv
    inline constexpr Function<0x169d90, void(Address chara2)> InitEyeCamera{}; // InitEyeCamera__FP10CCharacter
    inline constexpr Function<0x169dd0, void(Address camera2, Address chara2, int right)> EyeCamera{}; // EyeCamera__FP7CCameraP10CCharacteri
    inline constexpr Function<0x169f80, void(Address cameraFollow)> EdInitCameraParam{}; // EdInitCameraParam__FP13CCameraFollow
    inline constexpr Function<0x169fd0, void()> EdMoveCharaInit{}; // EdMoveCharaInit__Fv
    inline constexpr Function<0x169ff0, void(Address camera2, Address chara2)> EdEyeCamera{}; // EdEyeCamera__FP7CCameraP10CCharacter
    inline constexpr Function<0x16a120, int()> EdCheckViewMode{}; // EdCheckViewMode__Fv
    inline constexpr Function<0x16a130, Float()> EdAGetViewAngleH{}; // EdAGetViewAngleH__Fv
    inline constexpr Function<0x16a140, Float()> EdAGetViewAngleV{}; // EdAGetViewAngleV__Fv
    inline constexpr Function<0x16a150, void(Float yaw, Float pitch)> EdASetViewAngle{}; // EdASetViewAngle__Fff
    inline constexpr Function<0x16a160, void()> EdMoveChara{}; // EdMoveChara__Fv
    inline constexpr Function<0x16d720, void(Address edEventInfo2, Address edEventParam)> EdInitHashigo{}; // EdInitHashigo__FP13ED_EVENT_INFOP14ED_EVENT_PARAM
    inline constexpr Function<0x16d7f0, int(Address edEventInfo2, Address edEventParam)> EdInitGotoInterior{}; // EdInitGotoInterior__FP13ED_EVENT_INFOP14ED_EVENT_PARAM
    inline constexpr Function<0x16d860, void(Address self, int width, int height, Float unitSize, Float unitAlt)> CEditArea_SetSize{}; // SetSize__9CEditAreaFiiff
    inline constexpr Function<0x16d880, void(Address self, Address out, Float x, Float y, Float z)> CEditArea_GetPos{}; // GetPos__9CEditAreaFP11CVector3<i>fff
    inline constexpr Function<0x16d920, void(Address self, Address out, int x, int y, int z)> CEditArea_GetPos2{}; // GetPos__9CEditAreaFP11CVector3<f>iii
    inline constexpr Function<0x16d990, void(Address self, int width, int height, int partsNo)> CEditArea_SetPartsNo{}; // SetPartsNo__9CEditAreaFiii
    inline constexpr Function<0x16da00, void(Address self, int width, int height, int partsId)> CEditArea_SetPartsID{}; // SetPartsID__9CEditAreaFiii
    inline constexpr Function<0x16da70, void(Address self, int width, int height, int partsExtra)> CEditArea_SetPartsExtra{}; // SetPartsExtra__9CEditAreaFiii
    inline constexpr Function<0x16dae0, void(Address self, int width, int height, int code)> CEditArea_SetCode{}; // SetCode__9CEditAreaFiii
    inline constexpr Function<0x16db50, int(Address self, int width, int height)> CEditArea_GetPartsID{}; // GetPartsID__9CEditAreaFii
    inline constexpr Function<0x16dbd0, int(Address self, int i, int j)> CEditArea_GetCode{}; // GetCode__9CEditAreaFii
    inline constexpr Function<0x16dc50, void(Address self, int width, int height, int alt)> CEditArea_SetAlt{}; // SetAlt__9CEditAreaFiii
    inline constexpr Function<0x16dce0, int(Address self, int width, int height)> CEditArea_GetAlt_i{}; // GetAlt_i__9CEditAreaFii
    inline constexpr Function<0x16dd60, Float(Address self, int width, int height)> CEditArea_GetAlt{}; // GetAlt__9CEditAreaFii
    inline constexpr Function<0x16ddf0, Float(Address self, Float x, Float y, Float z)> CEditArea_GetAlt2{}; // GetAlt__9CEditAreaFfff
    inline constexpr Function<0x16de40, int(Address self, Float x, Float y, Float z)> CEditArea_GetAlt_i2{}; // GetAlt_i__9CEditAreaFfff
    inline constexpr Function<0x16de90, int(Address self, int width, int height)> CEditArea_GetPartsExtra{}; // GetPartsExtra__9CEditAreaFii
    inline constexpr Function<0x16e010, void(Address self, int partsId, Address mapParts, Float x, Float y, Float z, int rotY)> CEditArea_SetMapParts{}; // SetMapParts__9CEditAreaFiP9CMapPartsfffi
    inline constexpr Function<0x16e210, void(Address self, int partsID, Address mapParts, Float x, Float y, Float z)> CEditArea_DeleteMapParts{}; // DeleteMapParts__9CEditAreaFiP9CMapPartsfff
    inline constexpr Function<0x16e470, int(Address self, int width, int height)> CEditArea_SetRiverParts{}; // SetRiverParts__9CEditAreaFii
    inline constexpr Function<0x16e8b0, int(Address self, int width, int height)> CEditArea_SetRoadParts{}; // SetRoadParts__9CEditAreaFii
    inline constexpr Function<0x16ebe0, int(Address self, Float x, Float y, Float z)> CEditArea_SearchPartsID{}; // SearchPartsID__9CEditAreaFfff
    inline constexpr Function<0x16ec40, int(Address self, Float x, Float y, Float z)> CEditArea_SearchPartsExtra{}; // SearchPartsExtra__9CEditAreaFfff
    inline constexpr Function<0x16ec90, void(Address self, Address pos, Float x, Float y, Float z)> CEditArea_GetGrid{}; // GetGrid__9CEditAreaFP11CVector3<f>fff
    inline constexpr Function<0x16ecf0, void(Address self)> CEditArea_RemakeGrid{}; // RemakeGrid__9CEditAreaFv
    inline constexpr Function<0x16eed0, void(Address self, Address boxCorners)> CEditArea_GetPartsBox{}; // GetPartsBox__9CEditAreaFP7CBoxVu0
    inline constexpr Function<0x16ef00, void(Address self)> CEditArea_MakePartsBox{}; // MakePartsBox__9CEditAreaFv
    inline constexpr Function<0x16f090, int(Address self, Float x, Float y, Float z)> CEditArea_CheckArea{}; // CheckArea__9CEditAreaFfff
    inline constexpr Function<0x16f140, int(Address self, Float x, Float y, Float z, int width, int height)> CEditArea_CheckAreaRect{}; // CheckAreaRect__9CEditAreaFfffii
    inline constexpr Function<0x16f200, int(Address self, Address mapParts, Float x, Float y, Float z, int turns)> CEditArea_CheckParts{}; // CheckParts__9CEditAreaFP9CMapPartsfffi
    inline constexpr Function<0x16f660, int(Address self, Address n1_Alloc, Float x, Float y, Float z)> CEditArea_PickUpPoly3{}; // PickUpPoly__9CEditAreaFP6CCPolyfff
    inline constexpr Function<0x16f730, int(Address self, Address collisionPoly, Address intRect)> CEditArea_PickUpPoly{}; // PickUpPoly__9CEditAreaFP6CCPoly8CRect<i>
    inline constexpr Function<0x16fa70, int(Address self, Address collisionPoly, Address boxCorners)> CEditArea_PickUpPoly2{}; // PickUpPoly__9CEditAreaFP6CCPoly7CBoxVu0
    inline constexpr Function<0x16fb50, int(Address self, Address intRect, Address parts, int maxParts)> CEditArea_GetPartsRect{}; // GetPartsRect__9CEditAreaFR8CRect<i>Pii
    inline constexpr Function<0x16fca0, void(Address self)> CEditArea_ChainWorkClear{}; // ChainWorkClear__9CEditAreaFv
    inline constexpr Function<0x16fd00, int(Address self, int width, int height, int goalX, int goalY)> CEditArea_CheckRiverChain{}; // CheckRiverChain__9CEditAreaFiiii
    inline constexpr Function<0x16fef0, void(Address self)> CEditArea_DrawGrid{}; // DrawGrid__9CEditAreaFv
    inline constexpr Function<0x16ffc0, void(Address self)> CEditArea_Clear{}; // Clear__9CEditAreaFv
    inline constexpr Function<0x170060, void(Address self)> CEditArea_Initialize{}; // Initialize__9CEditAreaFv
    inline constexpr Function<0x1700e0, void(Address self, int mapNo, int areaId)> CEditArea_SetMapInfo{}; // SetMapInfo__9CEditAreaFii
    inline constexpr Function<0x1700f0, int(Address self)> CEditArea_GetMapNo{}; // GetMapNo__9CEditAreaFv
    inline constexpr Function<0x170100, int(Address self)> CEditArea_GetAreaID{}; // GetAreaID__9CEditAreaFv
    inline constexpr Function<0x170110, void(Address self, Address gridFrame)> CEditArea_SetGridFrame{}; // SetGridFrame__9CEditAreaFP9CFrameVu1
    inline constexpr Function<0x170120, int(Address self)> CEditArea_GetGridFrame{}; // GetGridFrame__9CEditAreaFv
    inline constexpr Function<0x170130, void(Address self, Float offsetX, Float offsetY, Float offsetZ)> CEditArea_SetOffset{}; // SetOffset__9CEditAreaFfff
    inline constexpr Function<0x170150, void(Address self, Address vector)> CEditArea_GetOffset{}; // GetOffset__9CEditAreaFPf
    inline constexpr Function<0x170170, int(Address self)> CEditArea_GetWidth{}; // GetWidth__9CEditAreaFv
    inline constexpr Function<0x170180, int(Address self)> CEditArea_GetHeight{}; // GetHeight__9CEditAreaFv
    inline constexpr Function<0x170190, void(Address self, int width, int height, int infoData)> CEditArea_AddAlt{}; // AddAlt__9CEditAreaFiii
    inline constexpr Function<0x170200, Float(Address self)> CEditArea_GetUnitSize{}; // GetUnitSize__9CEditAreaFv
    inline constexpr Function<0x170210, Float(Address self)> CEditArea_GetUnitAlt{}; // GetUnitAlt__9CEditAreaFv
    inline constexpr Function<0x170220, Pointer<CEditArea>(Address self)> CEditArea_construct{}; // __ct__9CEditAreaFv
    inline constexpr Function<0x170250, void(int unused)> EdDDebug{}; // EdDDebug__Fi
    inline constexpr Function<0x170260, void(Address font)> EdDSetFont{}; // EdDSetFont__FP10CDebugFont
    inline constexpr Function<0x170270, void()> EdDDrawFont{}; // EdDDrawFont__Fv
    inline constexpr Function<0x170320, void()> EdDCheck{}; // EdDCheck__Fv
    inline constexpr Function<0x170350, void()> EdOutPutFile{}; // EdOutPutFile__Fv
    inline constexpr Function<0x1703d0, int(Address font, Address s)> AddStr{}; // AddStr__FP10CDebugFontPc
    inline constexpr Function<0x170450, void(Address name, Address v)> EdDPrintVector{}; // EdDPrintVector__FPcPf
    inline constexpr Function<0x170510, void(Address s)> EdDPrint{}; // EdDPrint__FPc
    inline constexpr Function<0x170550, void(Address eye, Address ref)> EdDMoveCamera{}; // EdDMoveCamera__FPfPf
    inline constexpr Function<0x1708d0, void(Address eye, Address ref)> EdDMoveCameraRef{}; // EdDMoveCameraRef__FPfPf
    inline constexpr Function<0x170b70, void(Address character2, Address camera2)> EdDMoveChara{}; // EdDMoveChara__FP10CCharacterP7CCamera
    inline constexpr Function<0x170fa0, void(Address frame2)> DrawBound{}; // DrawBound__FP6CFrame
    inline constexpr Function<0x171210, void(Address intVector, Address intVector2, int red, int green, int blue, int alpha)> DrawLine{}; // DrawLine__FPiPiUcUcUcUc
    inline constexpr Function<0x171480, void(Float now)> EdSetBgmVol{}; // EdSetBgmVol__Ff
    inline constexpr Function<0x1715d0, void(Float now)> EdAmbientPlay{}; // EdAmbientPlay__Ff
    inline constexpr Function<0x171610, void(Float scale)> EdSetAmbientVol{}; // EdSetAmbientVol__Ff
    inline constexpr Function<0x171630, void()> init_sound_src{}; // init_sound_src__Fv
    inline constexpr Function<0x171690, Pointer<SoundSrc>(int sound2)> get_sound_src{}; // get_sound_src__Fi
    inline constexpr Function<0x171730, int(int seNo)> check_se_play{}; // check_se_play__Fi
    inline constexpr Function<0x171800, void()> EdInitSoundSrc{}; // EdInitSoundSrc__Fv
    inline constexpr Function<0x171870, void()> EdPlaySoundSrc{}; // EdPlaySoundSrc__Fv
    inline constexpr Function<0x171ad0, void()> EdStopSoundSrc{}; // EdStopSoundSrc__Fv
    inline constexpr Function<0x171b70, Float(Address point, Address lineA, Address lineB, Address nearest)> GetDistLine{}; // GetDistLine__FPfPfPfPf
    inline constexpr Function<0x171d20, void(Float x, Address values, int interiorPartsNum, Address cameraPos, Address cameraDir)> EdSetSoundSrcVol{}; // EdSetSoundSrcVol__FfPP9CMapPartsiPfPf
    inline constexpr Function<0x172100, void(int doorKind, Address position)> EdDoorOpenSe{}; // EdDoorOpenSe__FiPf
    inline constexpr Function<0x172160, void(int doorKind, Address unused)> EdDoorCloseSe{}; // EdDoorCloseSe__FiPf
    inline constexpr Function<0x1721c0, int(int doorKind, int closing)> EdGetDoorMotion{}; // EdGetDoorMotion__Fii
    inline constexpr Function<0x172210, void(int level)> EdSetDOFLevel{}; // EdSetDOFLevel__Fi
    inline constexpr Function<0x1722a0, void(Address dof)> EdSetDOF{}; // EdSetDOF__FP19DEPTH_OF_FIELD_INFO
    inline constexpr Function<0x1722f0, void(int maxLevel)> EdDrawDOF{}; // EdDrawDOF__Fi
    inline constexpr Function<0x172350, void()> EdInitThunderEffect{}; // EdInitThunderEffect__Fv
    inline constexpr Function<0x172370, void(int weather, Address ground)> EdThunderEffect{}; // EdThunderEffect__FiP11CEditGround
    inline constexpr Function<0x1725f0, void(Address character2, int drawFlags, int npcCount, Address nPCharacter, Address npcDrawFlags, int shadow, Address edEventInfo2)> EdDrawCharacter{}; // EdDrawCharacter__FP10CCharacteriiP12CNPCharacterPiiP13ED_EVENT_INFO
    inline constexpr Function<0x172ac0, void(Address mapParts, Address editPartFunction, Address editEffectInfo, int effectCount)> EnterPartsEffect{}; // EnterPartsEffect__FP9CMapPartsP16EPARTS_FUNC_DATAP16EDIT_EFFECT_INFOi
    inline constexpr Function<0x172b90, int(int side)> ConvertItemNo{}; // ConvertItemNo__Fi
    inline constexpr Function<0x172bb0, int(int weaponId)> InvertItemNo{}; // InvertItemNo__Fi
    inline constexpr Function<0x172bd0, void()> EdUseItemInit{}; // EdUseItemInit__Fv
    inline constexpr Function<0x172c00, void(Address itemNos)> EdSetUseItem{}; // EdSetUseItem__FPi
    inline constexpr Function<0x172c80, int()> EdGetUseItem{}; // EdGetUseItem__Fv
    inline constexpr Function<0x172cb0, void(int chara2)> EdSetNameRegChara{}; // EdSetNameRegChara__Fi
    inline constexpr Function<0x172cc0, void(int shop)> EdSetShopNo{}; // EdSetShopNo__Fi
    inline constexpr Function<0x172cd0, int(int kind)> EdInitMenu{}; // EdInitMenu__Fi
    inline constexpr Function<0x172d30, int(Address camera2, Address texture)> EdInitModeFinish{}; // EdInitModeFinish__FP7CCameraP8CTexture
    inline constexpr Function<0x172f30, void()> EdExitMenu{}; // EdExitMenu__Fv
    inline constexpr Function<0x172f80, int()> EdMenuMode{}; // EdMenuMode__Fv
    inline constexpr Function<0x1730a0, void(int side, int itemNo, int btItemCount)> EdGetItem{}; // EdGetItem__Fiii
    inline constexpr Function<0x173180, int(int added)> EdAddMaxItem{}; // EdAddMaxItem__Fi
    inline constexpr Function<0x173210, int()> EdCheckItemOver{}; // EdCheckItemOver__Fv
    inline constexpr Function<0x173240, void()> EdClearItemOverFlag{}; // EdClearItemOverFlag__Fv
    inline constexpr Function<0x173270, int(int side)> EdCheckItem{}; // EdCheckItem__Fi
    inline constexpr Function<0x1732e0, int(int side)> EdCheckGetItem{}; // EdCheckGetItem__Fi
    inline constexpr Function<0x173350, void(int item, Address path, Address imgPath)> EdGetItemFile{}; // EdGetItemFile__FiPcPc
    inline constexpr Function<0x173380, void()> EdDrawItem{}; // EdDrawItem__Fv
    inline constexpr Function<0x1733e0, void(int message, int frames, int pos, int wait, Address values, int messageNo)> EdSetSystemMes{}; // EdSetSystemMes__FiiiiPii
    inline constexpr Function<0x1734a0, void(int message, int frames, int pos, Address values, int messageNo)> EdSetHelpMes{}; // EdSetHelpMes__FiiiPii
    inline constexpr Function<0x1735e0, void()> EdClearSystemMes{}; // EdClearSystemMes__Fv
    inline constexpr Function<0x173640, int()> EdSystemMesCheck{}; // EdSystemMesCheck__Fv
    inline constexpr Function<0x173660, void()> EdSystemMesStep{}; // EdSystemMesStep__Fv
    inline constexpr Function<0x173750, void()> EdSystemMesDraw{}; // EdSystemMesDraw__Fv
    inline constexpr Function<0x1737c0, void(int on)> EdEditMainHelpMes{}; // EdEditMainHelpMes__Fi
    inline constexpr Function<0x173830, void(int delay)> EdWalkToEditMes{}; // EdWalkToEditMes__Fi
    inline constexpr Function<0x173880, void(int show)> EdEditBuildHelpMes{}; // EdEditBuildHelpMes__Fi
    inline constexpr Function<0x173930, void()> EdEditMoveHelpMes{}; // EdEditMoveHelpMes__Fv
    inline constexpr Function<0x1739b0, void(int bait)> EdFishingWalkHelpMes{}; // EdFishingWalkHelpMes__Fi
    inline constexpr Function<0x173a20, void(int unused)> EdFishingAngleHelpMEs{}; // EdFishingAngleHelpMEs__Fi
    inline constexpr Function<0x173a30, void()> EdFishingLostEsaMes{}; // EdFishingLostEsaMes__Fv
    inline constexpr Function<0x173a70, void(int item, int param, int btItemCount, int frames)> EdItemGetMes{}; // EdItemGetMes__Fiiii
    inline constexpr Function<0x173aa0, void(Address box, Address item)> EdInitOpenItemBox{}; // EdInitOpenItemBox__FP9CFrameVu1P9CFrameVu1
    inline constexpr Function<0x173ac0, void(Address pos, Address rot)> EdSetOpenItemBox{}; // EdSetOpenItemBox__FPfPf
    inline constexpr Function<0x173b30, void()> EdStepOpenItemBox{}; // EdStepOpenItemBox__Fv
    inline constexpr Function<0x173d00, void()> EdDrawOpenItemBox{}; // EdDrawOpenItemBox__Fv
    inline constexpr Function<0x173e00, void(Address texture)> EdSaveFrameImage{}; // EdSaveFrameImage__F8CTexture
    inline constexpr Function<0x173e70, void()> EdSaveFrameImageTask{}; // EdSaveFrameImageTask__Fv
    inline constexpr Function<0x173ed0, void()> EdSaveFrameImageInit{}; // EdSaveFrameImageInit__Fv
    inline constexpr Function<0x173f00, int(Address clsMes)> EdMenuLoop{}; // EdMenuLoop__FP6ClsMes
    inline constexpr Function<0x1740f0, Float(Float hourFrom)> ConvertTime{}; // ConvertTime__Ff
    inline constexpr Function<0x174150, Float(Float editNowTime)> InvertTime{}; // InvertTime__Ff
    inline constexpr Function<0x1741a0, int(Address args)> CommandCD{}; // CommandCD__FPPv
    inline constexpr Function<0x1741d0, int(Address args)> test{}; // test__FPPv
    inline constexpr Function<0x1741e0, void()> InitInfo{}; // InitInfo__Fv
    inline constexpr Function<0x174390, void(Address info, Address file, int map)> LoadEditMapData{}; // LoadEditMapData__FP13EDIT_MAP_INFOPci
    inline constexpr Function<0x174ae0, void(Address args)> CommandSCN{}; // CommandSCN__FPPv
    inline constexpr Function<0x174b10, void(Address args)> CommandLIGHT_NO{}; // CommandLIGHT_NO__FPPv
    inline constexpr Function<0x174b60, void(Address args)> CommandAMBIENT{}; // CommandAMBIENT__FPPv
    inline constexpr Function<0x174be0, void(Address args)> CommandLIGHT_C{}; // CommandLIGHT_C__FPPv
    inline constexpr Function<0x174d70, void(Address args)> CommandFOG{}; // CommandFOG__FPPv
    inline constexpr Function<0x174e80, void(Address args)> CommandBG_COL{}; // CommandBG_COL__FPPv
    inline constexpr Function<0x174f00, void(Address args)> CommandBG_COL23{}; // CommandBG_COL2__FPPv
    inline constexpr Function<0x174f80, void(Address args)> CommandDOF{}; // CommandDOF__FPPv
    inline constexpr Function<0x175060, void(int a, int b, Address name)> CommandIMGSub{}; // CommandIMGSub__FiiPc
    inline constexpr Function<0x175100, void(Address args)> CommandGRD_IMG{}; // CommandGRD_IMG__FPPv
    inline constexpr Function<0x175130, void(Address args)> CommandBLD_IMG{}; // CommandBLD_IMG__FPPv
    inline constexpr Function<0x175160, void(Address args)> CommandSKY_IMG{}; // CommandSKY_IMG__FPPv
    inline constexpr Function<0x1751c0, void(Address args)> CommandSUN_IMG{}; // CommandSUN_IMG__FPPv
    inline constexpr Function<0x1751f0, void(Address args)> CommandWATER_IMG{}; // CommandWATER_IMG__FPPv
    inline constexpr Function<0x175220, void(Address args)> CommandFIRE_IMG{}; // CommandFIRE_IMG__FPPv
    inline constexpr Function<0x175250, void(Address args)> CommandFLER_IMG{}; // CommandFLER_IMG__FPPv
    inline constexpr Function<0x175280, void(Address args)> CommandIMG2{}; // CommandIMG__FPPv
    inline constexpr Function<0x1752b0, void(Address args)> CommandSKY{}; // CommandSKY__FPPv
    inline constexpr Function<0x175350, void(Address args)> CommandSUN{}; // CommandSUN__FPPv
    inline constexpr Function<0x1753f0, void(Address args)> CommandGROUND{}; // CommandGROUND__FPPv
    inline constexpr Function<0x175540, void(Address args)> CommandBUILD{}; // CommandBUILD__FPPv
    inline constexpr Function<0x175690, void(Address args)> CommandWATER{}; // CommandWATER__FPPv
    inline constexpr Function<0x1757e0, void(Address args)> CommandWATER_SURFACE{}; // CommandWATER_SURFACE__FPPv
    inline constexpr Function<0x175970, void(Address args)> CommandWATER_SHAKE{}; // CommandWATER_SHAKE__FPPv
    inline constexpr Function<0x175a10, void(Address args)> CommandEDITAREA{}; // CommandEDITAREA__FPPv
    inline constexpr Function<0x175b00, int(Address mapPartsInfo, Address source)> GenMdsName{}; // GenMdsName__FP14MAP_PARTS_INFOPc
    inline constexpr Function<0x175c90, void(Address args)> CommandBLD_PARTS{}; // CommandBLD_PARTS__FPPv
    inline constexpr Function<0x175d80, void(Address args)> CommandGRD_PARTS{}; // CommandGRD_PARTS__FPPv
    inline constexpr Function<0x175e70, void(Address args)> CommandPARTS_INFO{}; // CommandPARTS_INFO__FPPv
    inline constexpr Function<0x176080, void(Address args)> CommandROAD_PARTS{}; // CommandROAD_PARTS__FPPv
    inline constexpr Function<0x176170, void(Address args)> CommandROAD{}; // CommandROAD__FPPv
    inline constexpr Function<0x176260, void(Address args)> CommandRIVER_PARTS{}; // CommandRIVER_PARTS__FPPv
    inline constexpr Function<0x176350, void(Address args)> CommandRIVER{}; // CommandRIVER__FPPv
    inline constexpr Function<0x1764b0, void(Address args)> CommandBRIDGE_PARTS{}; // CommandBRIDGE_PARTS__FPPv
    inline constexpr Function<0x1765a0, void(Address args)> CommandLAKE_PARTS{}; // CommandLAKE_PARTS__FPPv
    inline constexpr Function<0x1766b0, void(Address args)> CommandON_RIVER_PARTS{}; // CommandON_RIVER_PARTS__FPPv
    inline constexpr Function<0x1767c0, void(Address args)> CommandOBJ_ANIME{}; // CommandOBJ_ANIME__FPPv
    inline constexpr Function<0x176970, void(Address unused)> CommandFIRE{}; // CommandFIRE__FPPv
    inline constexpr Function<0x176980, void(Address unused)> CommandFLAME{}; // CommandFLAME__FPPv
    inline constexpr Function<0x176990, void(Address unused)> CommandBRIGHT{}; // CommandBRIGHT__FPPv
    inline constexpr Function<0x1769a0, void(Address unused)> CommandOBJECT_TIMER{}; // CommandOBJECT_TIMER__FPPv
    inline constexpr Function<0x1769b0, void(Address args)> CommandENTRANCE{}; // CommandENTRANCE__FPPv
    inline constexpr Function<0x176bb0, void(Address args)> CommandMAPJUMP{}; // CommandMAPJUMP__FPPv
    inline constexpr Function<0x176cf0, void(Address args)> CommandPEOPLE{}; // CommandPEOPLE__FPPv
    inline constexpr Function<0x176df0, void(Address args)> CommandTIME_TABLE_NO{}; // CommandTIME_TABLE_NO__FPPv
    inline constexpr Function<0x176e20, void(Address args)> CommandTIME_TABLE{}; // CommandTIME_TABLE__FPPv
    inline constexpr Function<0x176ed0, void(Address args)> CommandTIME_STOP{}; // CommandTIME_STOP__FPPv
    inline constexpr Function<0x176ef0, void(Address args)> CommandSKY_FOLLOW{}; // CommandSKY_FOLLOW__FPPv
    inline constexpr Function<0x176f30, void(Address args)> CommandSHADOW_LEVEL{}; // CommandSHADOW_LEVEL__FPPv
    inline constexpr Function<0x176fb0, void(Address args)> CommandEDITAREA_RECT{}; // CommandEDITAREA_RECT__FPPv
    inline constexpr Function<0x177060, void(Address args)> CommandBGM_NO{}; // CommandBGM_NO__FPPv
    inline constexpr Function<0x1770a0, void(Address args)> CommandSOUND_SET{}; // CommandSOUND_SET__FPPv
    inline constexpr Function<0x1770e0, void(Address args)> CommandREVERBE2{}; // CommandREVERBE__FPPv
    inline constexpr Function<0x177260, void(Address args)> CommandMOTION_PARTS{}; // CommandMOTION_PARTS__FPPv
    inline constexpr Function<0x177330, void(Address args)> CommandPEOPLE23{}; // CommandPEOPLE2__FPPv
    inline constexpr Function<0x177410, void(Address args)> CommandSE_AMBIENT_OFF{}; // CommandSE_AMBIENT_OFF__FPPv
    inline constexpr Function<0x177430, void(Address args)> CommandWIND{}; // CommandWIND__FPPv
    inline constexpr Function<0x177480, void(Address args)> CommandTALK_EVENT{}; // CommandTALK_EVENT__FPPv
    inline constexpr Function<0x1774b0, void(Address args)> CommandCHARA_AMBIENT{}; // CommandCHARA_AMBIENT__FPPv
    inline constexpr Function<0x177530, void(Address args)> CommandTALK_ROT{}; // CommandTALK_ROT__FPPv
    inline constexpr Function<0x177550, void(Address args)> CommandTALK_DIR{}; // CommandTALK_DIR__FPPv
    inline constexpr Function<0x177570, void(Address args)> CommandPEOPLE_LIST{}; // CommandPEOPLE_LIST__FPPv
    inline constexpr Function<0x1775c0, int()> FishingDrawCheck{}; // FishingDrawCheck__Fv
    inline constexpr Function<0x177610, int(Address name)> EdLoadFile{}; // EdLoadFile__FPc
    inline constexpr Function<0x177690, int(Float motionTimeA, Float motionTimeB, Float time)> CheckMotionTime{}; // CheckMotionTime__Ffff
    inline constexpr Function<0x177720, void(Float now)> PlayAmbient{}; // PlayAmbient__Ff
    inline constexpr Function<0x177750, void()> StopAllSound{}; // StopAllSound__Fv
    inline constexpr Function<0x177760, void(int soundOffCount)> EdSetSoundOffCount{}; // EdSetSoundOffCount__Fi
    inline constexpr Function<0x177790, void(Address out)> GetLanguageName{}; // GetLanguageName__FPc
    inline constexpr Function<0x1777d0, void(Address editDataDir)> GetEditDataDir{}; // GetEditDataDir__FPc
    inline constexpr Function<0x177800, void()> LoadScript{}; // LoadScript__Fv
    inline constexpr Function<0x1779f0, int(int startEvent, Address camera2)> RunEvent{}; // RunEvent__FiP7CCamera
    inline constexpr Function<0x177ac0, void(int startSystemEvent, Address camera2)> RunSystemEvent{}; // RunSystemEvent__FiP7CCamera
    inline constexpr Function<0x177b70, void(int event2, int priority)> FadeOutToEvent{}; // FadeOutToEvent__Fii
    inline constexpr Function<0x177bf0, void()> EditSave{}; // EditSave__Fv
    inline constexpr Function<0x177c80, void()> EditLoad{}; // EditLoad__Fv
    inline constexpr Function<0x177d40, void()> EditExit{}; // EditExit__Fv
    inline constexpr Function<0x177e20, void()> InitWorkBuffer{}; // InitWorkBuffer__Fv
    inline constexpr Function<0x177ec0, int()> run_event_check{}; // run_event_check__Fv
    inline constexpr Function<0x177f40, void()> CheckKeyLock{}; // CheckKeyLock__Fv
    inline constexpr Function<0x177fa0, void()> EdSetFlag{}; // EdSetFlag__Fv
    inline constexpr Function<0x178050, int(int flag)> EdGetMapFlag{}; // EdGetMapFlag__Fi
    inline constexpr Function<0x178090, void(int mapFlag, int on)> EdSetMapFlag{}; // EdSetMapFlag__Fii
    inline constexpr Function<0x1780e0, void()> PauseOffCheck{}; // PauseOffCheck__Fv
    inline constexpr Function<0x178110, void()> EdExitLoop{}; // EdExitLoop__Fv
    inline constexpr Function<0x178120, void()> EdDrawOffAll{}; // EdDrawOffAll__Fv
    inline constexpr Function<0x178130, void()> EdDrawOnAll{}; // EdDrawOnAll__Fv
    inline constexpr Function<0x178140, Float()> EdGetClock{}; // EdGetClock__Fv
    inline constexpr Function<0x178170, void(Float hourFrom)> EdSetClock{}; // EdSetClock__Ff
    inline constexpr Function<0x1781d0, void()> EdInitMesParam{}; // EdInitMesParam__Fv
    inline constexpr Function<0x178380, void(Address unused)> EditInit{}; // EditInit__FPv
    inline constexpr Function<0x1797b0, void()> cat_end{}; // cat_end__Fv
    inline constexpr Function<0x1797e0, int()> EditLoop{}; // EditLoop__Fv
    inline constexpr Function<0x17b7d0, void()> MainDraw{}; // MainDraw__Fv
    inline constexpr Function<0x17c9b0, void()> ParamDraw{}; // ParamDraw__Fv
    inline constexpr Function<0x17cbe0, void(int drawNpcCursor)> EdSetCharaCursor{}; // EdSetCharaCursor__Fi
    inline constexpr Function<0x17cbf0, void(Address points, int count2)> EdDrawSysCursor{}; // EdDrawSysCursor__FP14ED_EVENT_POINTi
    inline constexpr Function<0x17d010, void()> EdStartDrawDay{}; // EdStartDrawDay__Fv
    inline constexpr Function<0x17d030, void()> EdInitDrawDay{}; // EdInitDrawDay__Fv
    inline constexpr Function<0x17d040, void()> DrawDay{}; // DrawDay__Fv
    inline constexpr Function<0x17d9f0, void()> DrawSysGra{}; // DrawSysGra__Fv
    inline constexpr Function<0x17db60, void(int x, int y)> EdDrawClock{}; // EdDrawClock__Fii
    inline constexpr Function<0x17dd10, void()> MainMode{}; // MainMode__Fv
    inline constexpr Function<0x17dd40, int(Address root, Address name, int on)> FrameOnOff{}; // FrameOnOff__FP6CFramePci
    inline constexpr Function<0x17ddb0, void()> EditPartsObjectOnOff{}; // EditPartsObjectOnOff__Fv
    inline constexpr Function<0x17de60, void()> EditMode{}; // EditMode__Fv
    inline constexpr Function<0x17dea0, void()> MainEditMode{}; // MainEditMode__Fv
    inline constexpr Function<0x17e650, void()> OpenDoorMode{}; // OpenDoorMode__Fv
    inline constexpr Function<0x17e770, void()> TalkMode{}; // TalkMode__Fv
    inline constexpr Function<0x17e970, void()> EventMode{}; // EventMode__Fv
    inline constexpr Function<0x17ece0, void()> GotoDungeon{}; // GotoDungeon__Fv
    inline constexpr Function<0x17ecf0, void()> EdDeleteE05RoboParts{}; // EdDeleteE05RoboParts__Fv
    inline constexpr Function<0x17ede0, void(Address name, int entrance, int door, Address event2, int runEvent)> GotoInterior{}; // GotoInterior__FPciiP14ED_EVENT_PARAMi
    inline constexpr Function<0x17f2c0, void(Address camera2)> MoveCamera{}; // MoveCamera__FP13CCameraFollow
    inline constexpr Function<0x17f3f0, int(Address n1_Alloc, Address boxCorners)> GetCollision{}; // GetCollision__FP6CCPolyP7CBoxVu0
    inline constexpr Function<0x17f460, void()> MoveChara{}; // MoveChara__Fv
    inline constexpr Function<0x17f9a0, void()> VillagerCollision{}; // VillagerCollision__Fv
    inline constexpr Function<0x17fd20, int(Address pos)> CheckEditToWalk{}; // CheckEditToWalk__FPf
    inline constexpr Function<0x1800c0, void()> MoveEditCursor{}; // MoveEditCursor__Fv
    inline constexpr Function<0x180c00, void()> LoadTexture{}; // LoadTexture__Fv
    inline constexpr Function<0x181480, void(Address file, Address name, Address alloc)> EdLoadMainChara{}; // EdLoadMainChara__FPcPcP14CDataAlloc2<1>
    inline constexpr Function<0x1815e0, void()> LoadGroundData{}; // LoadGroundData__Fv
    inline constexpr Function<0x182390, void()> LoadObjectParts{}; // LoadObjectParts__Fv
    inline constexpr Function<0x1828b0, Pointer<PtsInfo>(Address mapParts, Address ptsPart, Address mapPartsInfo, Address objAnimeSeq, Address r8, Address r9, Address edEventPoint, Address mapParts2)> LoadPTS3{}; // LoadPTS__FP9CMapPartsPUiP14MAP_PARTS_INFOP13OBJ_ANIME_SEQP16EDIT_EFFECT_INFOP17EDIT_OBJECT_TIMERP14ED_EVENT_POINTP9CMapParts
    inline constexpr Function<0x183010, void(Address mapParts, Address mapPartsInfo, Address objAnimeSeq, Address effects, Address objTimers, Address eventPoints)> LoadPTS2{}; // LoadPTS__FP9CMapPartsP14MAP_PARTS_INFOP13OBJ_ANIME_SEQP16EDIT_EFFECT_INFOP17EDIT_OBJECT_TIMERP14ED_EVENT_POINT
    inline constexpr Function<0x1831c0, void(Address mapParts, Address names)> LoadMapObject{}; // LoadMapObject__FP9CMapPartsPPc
    inline constexpr Function<0x1831d0, void(Address vif1Packet, Address texture, Address intRect, Address intRect2, int centerX, int centerY, Float editNowTime, int alpha)> set2DSpriteRot{}; // set2DSpriteRot__FP13sceVif1PacketP8CTextureRC8CRect<i>RC8CRect<i>iifUc
    inline constexpr Function<0x183760, Pointer<C3DSprite>(Address self)> C3DSprite_construct{}; // __ct__9C3DSpriteFv
    inline constexpr Function<0x1837a0, void(Address mapParts, Address mapParts2, Address dataAlloc)> CopyCMapParts{}; // CopyCMapParts__FP9CMapPartsP9CMapPartsP14CDataAlloc2<1>
    inline constexpr Function<0x1838f0, int(Address mapObject, Address local, Address vector)> GetPosRot{}; // GetPosRot__FP10CMapObjectPfPf
    inline constexpr Function<0x183a10, Pointer<EdEventPoint>(Address edEventPoint, int pointCount)> GetNewEventPoint{}; // GetNewEventPoint__FP14ED_EVENT_POINTi
    inline constexpr Function<0x183a60, int(Address point2, Float now)> CheckEventPoint{}; // CheckEventPoint__FP14ED_EVENT_POINTf
    inline constexpr Function<0x183c40, Pointer<EdEventPoint>(Address object, Address editPartFunction, Address edEventPoint, int pointCount)> GetNewEventPoint2{}; // GetNewEventPoint__FP9CMapPartsP16EPARTS_FUNC_DATAP14ED_EVENT_POINTi
    inline constexpr Function<0x183d50, int(Address object, Address kinds, Address editPartFunction, int functionCount, Address edEventPoint, int pointCount)> EdInitEventPoint{}; // EdInitEventPoint__FP9CMapPartsPsP16EPARTS_FUNC_DATAiP14ED_EVENT_POINTi
    inline constexpr Function<0x184350, int(Address edEventPoint, int eventPointsNum, Address edEventParam, Address position, Address angles, Float now)> EdGetEvent{}; // EdGetEvent__FP14ED_EVENT_POINTiP14ED_EVENT_PARAMPfPff
    inline constexpr Function<0x184750, void(Address points, int count2, Float range)> EdEventPointDraw{}; // EdEventPointDraw__FP14ED_EVENT_POINTif
    inline constexpr Function<0x184a50, int(Address pos, Address points, int count2, Address poly, Float range)> EdEventPointCpPoly{}; // EdEventPointCpPoly__FPfP14ED_EVENT_POINTiP6CCPolyf
    inline constexpr Function<0x184cb0, int(Address edEventParam, Address name, int target, Float now)> EdSearchEvent{}; // EdSearchEvent__FP14ED_EVENT_PARAMPcif
    inline constexpr Function<0x184eb0, void(int unused, Address names)> EdMapJump{}; // EdMapJump__FiPc
    inline constexpr Function<0x1850a0, void(Address mapParts, Address editPartsInfo2, int on)> EdPartsObjectOnOff{}; // EdPartsObjectOnOff__FP9CMapPartsP14EDITPARTS_INFOi
    inline constexpr Function<0x1852b0, void()> EdInitVillagerControl{}; // EdInitVillagerControl__Fv
    inline constexpr Function<0x185320, void(Address editMapInfo)> EdCreateVillagerTable{}; // EdCreateVillagerTable__FP13EDIT_MAP_INFO
    inline constexpr Function<0x1854c0, void(Float now, Address editMapInfo)> EdInitVillagerTable{}; // EdInitVillagerTable__FfP13EDIT_MAP_INFO
    inline constexpr Function<0x185560, void(int villagerNo, int priority)> EdVillagerAppearOut{}; // EdVillagerAppearOut__Fii
    inline constexpr Function<0x1855d0, void(int villagerNo, int priority)> EdVillagerAppearIn{}; // EdVillagerAppearIn__Fii
    inline constexpr Function<0x185640, void(int villagerNo, int priority)> EdVillagerAppearOff{}; // EdVillagerAppearOff__Fii
    inline constexpr Function<0x1856b0, void(int villagerNo, int priority)> EdVillagerAppearOn{}; // EdVillagerAppearOn__Fii
    inline constexpr Function<0x185720, void(int villagerNo, int moveTo, int priority)> EdVillagerAppearMove{}; // EdVillagerAppearMove__Fiii
    inline constexpr Function<0x185780, void(Address villagerInfo)> RestoreVillagerInfo{}; // RestoreVillagerInfo__FP13VILLAGER_INFO
    inline constexpr Function<0x1857e0, void(Address villagerInfo, Float now, Address editMapInfo)> EdSelectVillager{}; // EdSelectVillager__FP13VILLAGER_INFOfP13EDIT_MAP_INFO
    inline constexpr Function<0x185af0, int(int chosen, Address villagerInfo)> EdCheckVillagerIn{}; // EdCheckVillagerIn__FiP13VILLAGER_INFO
    inline constexpr Function<0x185c50, int(int villagerNo, Address villagerInfo, Address editGround)> EdCheckVillager{}; // EdCheckVillager__FiP13VILLAGER_INFOP11CEditGround
    inline constexpr Function<0x185d50, int(Address villagerInfo)> GetRandomVillager{}; // GetRandomVillager__FP13VILLAGER_INFO
    inline constexpr Function<0x185e40, int(Address villagerInfo)> GetRandomMoveVillager{}; // GetRandomMoveVillager__FP13VILLAGER_INFO
    inline constexpr Function<0x185f40, void(Address villagerInfo, Address editGround, Address edVillagerPick)> EdInitVilager{}; // EdInitVilager__FP13VILLAGER_INFOP11CEditGroundP1
    inline constexpr Function<0x1860c0, void(Address readBuffer, Address charaName, Address nPCharacter, Address alloc)> EdLoadVillager2{}; // EdLoadVillager__FPUiPcP12CNPCharacterP14CDataAlloc2<1>
    inline constexpr Function<0x186290, void(Address charaName, Address nPCharacter, Address alloc)> EdLoadVillager{}; // EdLoadVillager__FPcP12CNPCharacterP14CDataAlloc2<1>
    inline constexpr Function<0x186360, void(Address nPCharacter, Address villagerInfo, Address editGround)> EdInitVillagerOnOff{}; // EdInitVillagerOnOff__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround
    inline constexpr Function<0x186510, void(Address nPCharacter, Address villagerInfo, Address editGround, Address matrix)> EdInitVilagerPosition{}; // EdInitVilagerPosition__FP12CNPCharacterP13VILLAGER_INFOP11CEditGroundPA4_f
    inline constexpr Function<0x186cf0, void(Address camera2, Address character2, Address nPCharacter, Address values, Address distances)> GetNearVill{}; // GetNearVill__FP7CCameraP10CCharacterP12CNPCharacterPiPf
    inline constexpr Function<0x186ef0, void(Address villagerInfo)> EdMoveVillager{}; // EdMoveVillager__FP13VILLAGER_INFO
    inline constexpr Function<0x1874b0, void(Address villagerInfo)> EdMoveVillagerSubMap{}; // EdMoveVillagerSubMap__FP13VILLAGER_INFO
    inline constexpr Function<0x187710, void(Address nPCharacter, Address r5, Address editGround)> EdSetVillagerNextPos{}; // EdSetVillagerNextPos__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround
    inline constexpr Function<0x187dd0, int(Float now, Float from, Float to)> EdCheckTime{}; // EdCheckTime__Ffff
    inline constexpr Function<0x187e60, int(Float now)> EdGetTime{}; // EdGetTime__Ff
    inline constexpr Function<0x187f50, void(Address matrix, Float slope)> EdLimitShadowLight{}; // EdLimitShadowLight__FPA4_ff
    inline constexpr Function<0x187f90, void(Float editNowTime, Address skyFrames, Address frame2, Address frame3, Address camera2, Address skyFollow)> EdDrawSky{}; // EdDrawSky__FfPP9CFrameVu1PP6CFrameP9CFrameVu1P7CCameraPi
    inline constexpr Function<0x188a20, void(Float now, Address frame3)> EdDrawLensFlare{}; // EdDrawLensFlare__FfPP6CFrame
    inline constexpr Function<0x188d50, void(Float editNowTime, int edDrawSwitches, Address editMapInfo, Address frameVu1)> EdSetLightParam{}; // EdSetLightParam__FfiP13EDIT_MAP_INFOP9CFrameVu1
    inline constexpr Function<0x189570, int(Address initPartsInfo, Address editPartsInfoHeader)> EdInitToEPInfo{}; // EdInitToEPInfo__FP14INIT_PARTSINFOP18EPARTS_INFO_HEADER
    inline constexpr Function<0x1896d0, void()> EdFadeInit{}; // EdFadeInit__Fv
    inline constexpr Function<0x189710, void(int frames, Float r, Float g, Float b)> EdFadeIn{}; // EdFadeIn__Fifff
    inline constexpr Function<0x189790, void(int frames, Float r, Float g, Float b)> EdFadeOut{}; // EdFadeOut__Fifff
    inline constexpr Function<0x189810, int()> EdFadeOutCheck{}; // EdFadeOutCheck__Fv
    inline constexpr Function<0x189820, void(Address vector)> EdGetFadeColor{}; // EdGetFadeColor__FPf
    inline constexpr Function<0x189860, void()> EdFadeInOut{}; // EdFadeInOut__Fv
    inline constexpr Function<0x189a10, Float(Address vector)> GetMaxHeightCursor{}; // GetMaxHeightCursor__FPf
    inline constexpr Function<0x189b80, void(Address vector, Address move)> LimitEditCursorPos{}; // LimitEditCursorPos__FPfPf
    inline constexpr Function<0x18a110, void(Address se, int vol)> DoEdSePlay{}; // EdSePlay__F11ED_SOUND_IDi
    inline constexpr Function<0x18a150, Pointer<EdSprite>(int i)> GetSprite{}; // GetSprite__Fi
    inline constexpr Function<0x18a190, void(Address edSprite)> InitSprite{}; // InitSprite__FP9ED_SPRITE
    inline constexpr Function<0x18a1f0, Pointer<ObjAnimeSeq>(int animeNo)> GetObjAnime{}; // GetObjAnime__Fi
    inline constexpr Function<0x18a230, void(int animeNo)> ClearObjAnime{}; // ClearObjAnime__Fi
    inline constexpr Function<0x18a2b0, void()> EdEventPause{}; // EdEventPause__Fv
    inline constexpr Function<0x18a2d0, int(int flagNo, int value)> SetWorkFlag{}; // SetWorkFlag__Fii
    inline constexpr Function<0x18a310, int(int flagNo)> GetWorkFlag{}; // GetWorkFlag__Fi
    inline constexpr Function<0x18a350, int(Address scriptStackData)> GetStackInt{}; // GetStackInt__FP12RS_STACKDATA
    inline constexpr Function<0x18a3a0, Float(Address scriptStackData)> GetStackFloat{}; // GetStackFloat__FP12RS_STACKDATA
    inline constexpr Function<0x18a3d0, int(Address scriptStackData)> GetStackString{}; // GetStackString__FP12RS_STACKDATA
    inline constexpr Function<0x18a3e0, void(Address args, int argCount)> SetStack{}; // SetStack__FP12RS_STACKDATAi
    inline constexpr Function<0x18a400, void(Address scriptStackData, Float value)> SetStack2{}; // SetStack__FP12RS_STACKDATAf
    inline constexpr Function<0x18a420, void()> PrintMemory{}; // PrintMemory__Fv
    inline constexpr Function<0x18a430, int(int handleNo)> GetObjHandle{}; // GetObjHandle__Fi
    inline constexpr Function<0x18a470, int(int handleNo, Address mapParts, Address frameName)> SetObjHandle2{}; // SetObjHandle__FiP9CMapPartsPc
    inline constexpr Function<0x18a640, int(int handleNo, Address character2, Address frameName)> SetObjHandle3{}; // SetObjHandle__FiP10CCharacterPc
    inline constexpr Function<0x18a780, int(int handleNo, Address frames)> SetObjHandle{}; // SetObjHandle__FiP6CFrame
    inline constexpr Function<0x18a7f0, void(Address objectHandle, int shown)> obj_draw{}; // obj_draw__FP10OBJ_HANDLEi
    inline constexpr Function<0x18a870, void(Address objectHandle, Address position)> set_obj_pos{}; // set_obj_pos__FP10OBJ_HANDLEPf
    inline constexpr Function<0x18a930, void(Address objectHandle, Address out)> get_obj_pos{}; // get_obj_pos__FP10OBJ_HANDLEPf
    inline constexpr Function<0x18a9e0, void(Address objectHandle, Address out)> get_obj_world_pos{}; // get_obj_world_pos__FP10OBJ_HANDLEPf
    inline constexpr Function<0x18aaa0, void(Address objectHandle, Address vector)> set_obj_rot{}; // set_obj_rot__FP10OBJ_HANDLEPf
    inline constexpr Function<0x18aba0, void(Address objectHandle, Address xyz)> get_obj_rot{}; // get_obj_rot__FP10OBJ_HANDLEPf
    inline constexpr Function<0x18ac50, void(Address objectHandle, Address scale)> set_obj_scale{}; // set_obj_scale__FP10OBJ_HANDLEPf
    inline constexpr Function<0x18ad10, void(Address objectHandle, Address out)> get_obj_scale{}; // get_obj_scale__FP10OBJ_HANDLEPf
    inline constexpr Function<0x18add0, void(int animeNo, int handleNo, int type, int mode, Address speeds, Address from, Address goal)> init_obj_anime{}; // init_obj_anime__FiiiiPfPfPf
    inline constexpr Function<0x18aea0, void(Address objectHandle, Address objectHandle2)> sync_obj_obj{}; // sync_obj_obj__FP10OBJ_HANDLEP10OBJ_HANDLE
    inline constexpr Function<0x18af60, void(Address objectHandle)> release_obj_obj{}; // release_obj_obj__FP10OBJ_HANDLE
    inline constexpr Function<0x18afd0, void(Address objectHandle, Address frameAttributes, int attr, int on)> set_attr_obj{}; // set_attr_obj__FP10OBJ_HANDLER10CFrameAttrii
    inline constexpr Function<0x18b090, Pointer<CActionSeq>(int seqNo)> GetActSeq{}; // GetActSeq__Fi
    inline constexpr Function<0x18b0e0, void(Address character2, Address target, Float rate)> turn_chara{}; // turn_chara__FP10CCharacterPff
    inline constexpr Function<0x18b1b0, Pointer<CCharacter>(int unused)> GetScene{}; // GetScene__Fi
    inline constexpr Function<0x18b1c0, int(int villagerCount)> GetNPC{}; // GetNPC__Fi
    inline constexpr Function<0x18b210, Pointer<CCharacter>(int villagerCount)> GetChara{}; // GetChara__Fi
    inline constexpr Function<0x18b280, Pointer<CFrame>(int itemFrame)> GetItemFrame{}; // GetItemFrame__Fi
    inline constexpr Function<0x18b2c0, void(int itemFrame)> DeleteItemFrame{}; // DeleteItemFrame__Fi
    inline constexpr Function<0x18b320, Pointer<int>(int villagerNo)> GetVillagerInfo{}; // GetVillagerInfo__Fi
    inline constexpr Function<0x18b360, void(Address point2, Address turn2)> SetWorldCoord{}; // SetWorldCoord__FPfPf
    inline constexpr Function<0x18b430, void(Address out, Address in)> GetWorldPos{}; // GetWorldPos__FPfPf
    inline constexpr Function<0x18b480, Float(Float angle)> GetWorldRotY{}; // GetWorldRotY__Ff
    inline constexpr Function<0x18b4d0, void(Address worldRot, Address angles)> GetWorldRot{}; // GetWorldRot__FPfPf
    inline constexpr Function<0x18b510, void(Address out, Address in)> GetLocalPos{}; // GetLocalPos__FPfPf
    inline constexpr Function<0x18b560, Float(Float atan2f2)> GetLocalRotY{}; // GetLocalRotY__Ff
    inline constexpr Function<0x18b5b0, void(Address localRot, Address angles)> GetLocalRot{}; // GetLocalRot__FPfPf
    inline constexpr Function<0x18b5f0, void(Address scriptStackData, Address in)> GetPosition{}; // GetPosition__FP12RS_STACKDATAPf
    inline constexpr Function<0x18b650, void(Address scriptStackData, Address in)> SetPosition{}; // SetPosition__FP12RS_STACKDATAPf
    inline constexpr Function<0x18b6d0, void(Address scriptStackData, Address out)> GetRotation{}; // GetRotation__FP12RS_STACKDATAPf
    inline constexpr Function<0x18b730, void(Address scriptStackData, Address vector)> SetRotation{}; // SetRotation__FP12RS_STACKDATAPf
    inline constexpr Function<0x18b7b0, void(Address fileName, Address path)> GetFileName{}; // GetFileName__FPcPc
    inline constexpr Function<0x18b830, int(Address args, int argCount)> _TEST{}; // _TEST__FP12RS_STACKDATAi
    inline constexpr Function<0x18b840, int(int a0)> exch_ok_cancel{}; // exch_ok_cancel__Fi
    inline constexpr Function<0x18b880, int(Address args, int argCount)> _GET_PADON{}; // _GET_PADON__FP12RS_STACKDATAi
    inline constexpr Function<0x18b8f0, int(Address args, int argCount)> _GET_PADDOWN{}; // _GET_PADDOWN__FP12RS_STACKDATAi
    inline constexpr Function<0x18b960, int(Address args, int argCount)> _GET_PADUP{}; // _GET_PADUP__FP12RS_STACKDATAi
    inline constexpr Function<0x18b9d0, int(Address args, int argCount)> _GET_APAD{}; // _GET_APAD__FP12RS_STACKDATAi
    inline constexpr Function<0x18bac0, int(Address args, int argCount)> _GET_RANDOM{}; // _GET_RANDOM__FP12RS_STACKDATAi
    inline constexpr Function<0x18bb20, int(Address args, int argCount)> _SET_RETURN_CODE{}; // _SET_RETURN_CODE__FP12RS_STACKDATAi
    inline constexpr Function<0x18bb50, int(Address args, int argCount)> _NEXT_EVENT{}; // _NEXT_EVENT__FP12RS_STACKDATAi
    inline constexpr Function<0x18bb80, int(Address args, int argCount)> _GOTO_INTERIOR{}; // _GOTO_INTERIOR__FP12RS_STACKDATAi
    inline constexpr Function<0x18bc30, int(Address args, int count2)> _SET_WORLD_COORD{}; // _SET_WORLD_COORD__FP12RS_STACKDATAi
    inline constexpr Function<0x18bd70, int(Address args, int argCount)> _INITIALIZE{}; // _INITIALIZE__FP12RS_STACKDATAi
    inline constexpr Function<0x18bda0, int(Address args, int argCount)> _EXIT_CODE{}; // _EXIT_CODE__FP12RS_STACKDATAi
    inline constexpr Function<0x18bdd0, int(Address args, int argCount)> _DRAW_EXCLAMATION_MARK{}; // _DRAW_EXCLAMATION_MARK__FP12RS_STACKDATAi
    inline constexpr Function<0x18bdf0, int(Address args, int count2)> _GOTO_USE_ITEM{}; // _GOTO_USE_ITEM__FP12RS_STACKDATAi
    inline constexpr Function<0x18bec0, int(Address args, int argCount)> _NAME_REGISTRY{}; // _NAME_REGISTRY__FP12RS_STACKDATAi
    inline constexpr Function<0x18bf00, int(Address ret, int count2)> _WORLD_MAP{}; // _WORLD_MAP__FP12RS_STACKDATAi
    inline constexpr Function<0x18bf40, int(Address args, int count2)> _SKIP{}; // _SKIP__FP12RS_STACKDATAi
    inline constexpr Function<0x18bf70, int(Address args, int argCount)> _GOTO_OUTSIDE{}; // _GOTO_OUTSIDE__FP12RS_STACKDATAi
    inline constexpr Function<0x18bfb0, int(Address args, int argCount)> _FINISH{}; // _FINISH__FP12RS_STACKDATAi
    inline constexpr Function<0x18bfe0, int(Address args, int argCount)> _MAP_JUMP{}; // _MAP_JUMP__FP12RS_STACKDATAi
    inline constexpr Function<0x18c060, int(Address ret, int count2)> _GET_OLD_MAPNO{}; // _GET_OLD_MAPNO__FP12RS_STACKDATAi
    inline constexpr Function<0x18c090, int(Address args, int argCount)> _SET_DUNGEON_FLOOR{}; // _SET_DUNGEON_FLOOR__FP12RS_STACKDATAi
    inline constexpr Function<0x18c0c0, int(Address ret, int count2)> _GET_DUNGEON_FLOOR{}; // _GET_DUNGEON_FLOOR__FP12RS_STACKDATAi
    inline constexpr Function<0x18c0f0, int(Address args, int argCount)> _FADEOUT_TO_EVENT{}; // _FADEOUT_TO_EVENT__FP12RS_STACKDATAi
    inline constexpr Function<0x18c120, int(Address args, int argCount)> _MAP_JUMP_BGM_STOP{}; // _MAP_JUMP_BGM_STOP__FP12RS_STACKDATAi
    inline constexpr Function<0x18c150, int(Address args, int argCount)> _MAP_JUMP_BGM_PLAY{}; // _MAP_JUMP_BGM_PLAY__FP12RS_STACKDATAi
    inline constexpr Function<0x18c180, int(Address args, int argCount)> _GOTO_FP_CHANGE{}; // _GOTO_FP_CHANGE__FP12RS_STACKDATAi
    inline constexpr Function<0x18c1a0, int(Address args, int argCount)> _GOTO_FISH_RANKING{}; // _GOTO_FISH_RANKING__FP12RS_STACKDATAi
    inline constexpr Function<0x18c1c0, int(Address args, int count2)> _GOTO_CHANGE_ESA{}; // _GOTO_CHANGE_ESA__FP12RS_STACKDATAi
    inline constexpr Function<0x18c250, int(Address args, int argCount)> _SET_CURRENT_DIR{}; // _SET_CURRENT_DIR__FP12RS_STACKDATAi
    inline constexpr Function<0x18c2a0, int()> get_pack_file{}; // get_pack_file__Fv
    inline constexpr Function<0x18c2c0, int()> get_buffer{}; // get_buffer__Fv
    inline constexpr Function<0x18c2f0, int(Address args, int count2)> _ACTIVE_FILE_BUFFER{}; // _ACTIVE_FILE_BUFFER__FP12RS_STACKDATAi
    inline constexpr Function<0x18c350, int(Address args, int count2)> _LOAD_CHR_FILE{}; // _LOAD_CHR_FILE__FP12RS_STACKDATAi
    inline constexpr Function<0x18c470, int(Address args, int count2)> _LOAD_SYNC{}; // _LOAD_SYNC__FP12RS_STACKDATAi
    inline constexpr Function<0x18c4d0, int(Address args, int argCount)> _LOAD_CHARA{}; // _LOAD_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x18c710, int(Address args, int argCount)> _LOAD_CHARA_TEXTURE{}; // _LOAD_CHARA_TEXTURE__FP12RS_STACKDATAi
    inline constexpr Function<0x18c8e0, int(Address args, int argCount)> _LOAD_SPRITE_TEXTURE{}; // _LOAD_SPRITE_TEXTURE__FP12RS_STACKDATAi
    inline constexpr Function<0x18ca50, int(Address args, int argCount)> _LOAD_BG_SPRITE_TEXTURE{}; // _LOAD_BG_SPRITE_TEXTURE__FP12RS_STACKDATAi
    inline constexpr Function<0x18cbc0, int(Address args, int argCount)> _LOAD_TEXTURE{}; // _LOAD_TEXTURE__FP12RS_STACKDATAi
    inline constexpr Function<0x18cd60, int(Address args, int argCount)> _LOAD_IN_VILLAGER{}; // _LOAD_IN_VILLAGER__FP12RS_STACKDATAi
    inline constexpr Function<0x18cf60, int(Address args, int argCount)> _LOAD_OUT_VILLAGER{}; // _LOAD_OUT_VILLAGER__FP12RS_STACKDATAi
    inline constexpr Function<0x18d120, int(Address args, int argCount)> _LOAD_VILLAGER{}; // _LOAD_VILLAGER__FP12RS_STACKDATAi
    inline constexpr Function<0x18d1a0, int(Address args, int argCount)> _CHECK_IN_VILLAGER{}; // _CHECK_IN_VILLAGER__FP12RS_STACKDATAi
    inline constexpr Function<0x18d210, int(Address args, int argCount)> _APPEAR_VILLAGER_ON{}; // _APPEAR_VILLAGER_ON__FP12RS_STACKDATAi
    inline constexpr Function<0x18d250, int(Address args, int argCount)> _APPEAR_VILLAGER_OFF{}; // _APPEAR_VILLAGER_OFF__FP12RS_STACKDATAi
    inline constexpr Function<0x18d290, int(Address args, int argCount)> _APPEAR_VILLAGER_OUT{}; // _APPEAR_VILLAGER_OUT__FP12RS_STACKDATAi
    inline constexpr Function<0x18d2d0, int(Address args, int argCount)> _APPEAR_VILLAGER_IN{}; // _APPEAR_VILLAGER_IN__FP12RS_STACKDATAi
    inline constexpr Function<0x18d310, int(Address args, int argCount)> _APPEAR_VILLAGER_MOVE{}; // _APPEAR_VILLAGER_MOVE__FP12RS_STACKDATAi
    inline constexpr Function<0x18d370, int(Address args, int argCount)> _DELETE_CHARA{}; // _DELETE_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x18d420, int(Address args, int argCount)> _INIT_CHARA{}; // _INIT_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x18d4b0, int(Address args, int count2)> _CLEAR_VILLAGER_BUFF{}; // _CLEAR_VILLAGER_BUFF__FP12RS_STACKDATAi
    inline constexpr Function<0x18d4f0, int(Address args, int argCount)> _CLEAR_EVENT_BUFF{}; // _CLEAR_EVENT_BUFF__FP12RS_STACKDATAi
    inline constexpr Function<0x18d540, int(Address args, int argCount)> _CLEAR_EVENT_EXBUFF{}; // _CLEAR_EVENT_EXBUFF__FP12RS_STACKDATAi
    inline constexpr Function<0x18d590, int(Address args, int argCount)> _LOAD_SCENE{}; // _LOAD_SCENE__FP12RS_STACKDATAi
    inline constexpr Function<0x18d6a0, int(Address args, int argCount)> _SYNC_SCENE_CHARA{}; // _SYNC_SCENE_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x18d7d0, int(Address args, int argCount)> _SYNC_SCENE_CAMERA{}; // _SYNC_SCENE_CAMERA__FP12RS_STACKDATAi
    inline constexpr Function<0x18d850, int(Address args, int argCount)> _RELEASE_SCENE_CHARA{}; // _RELEASE_SCENE_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x18d8e0, int(Address args, int argCount)> _RELEASE_SCENE_CAMERA{}; // _RELEASE_SCENE_CAMERA__FP12RS_STACKDATAi
    inline constexpr Function<0x18d930, int(Address args, int argCount)> _SET_SCENE_POS{}; // _SET_SCENE_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x18d9c0, int(Address args, int argCount)> _SET_SCENE_ROT{}; // _SET_SCENE_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x18da50, int(Address args, int argCount)> _LOAD_ITEM_FILE{}; // _LOAD_ITEM_FILE__FP12RS_STACKDATAi
    inline constexpr Function<0x18db10, int(Address args, int argCount)> _LOAD_ITEM{}; // _LOAD_ITEM__FP12RS_STACKDATAi
    inline constexpr Function<0x18dc80, int(Address args, int argCount)> _SYNC_CHARA_ITEM{}; // _SYNC_CHARA_ITEM__FP12RS_STACKDATAi
    inline constexpr Function<0x18dd60, int(Address args, int argCount)> _RELEASE_CHARA_ITEM{}; // _RELEASE_CHARA_ITEM__FP12RS_STACKDATAi
    inline constexpr Function<0x18ddb0, int(Address args, int argCount)> _DELETE_ITEM{}; // _DELETE_ITEM__FP12RS_STACKDATAi
    inline constexpr Function<0x18de00, int(Address args, int argCount)> _SYNC_CHARA_CHARA{}; // _SYNC_CHARA_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x18df30, int(Address args, int argCount)> _RELEASE_CHARA_CHARA{}; // _RELEASE_CHARA_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x18dfb0, int(Address args, int argCount)> _GET_CHARA_POS{}; // _GET_CHARA_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x18e020, int(Address args, int argCount)> _GET_CHARA_TALK_POS{}; // _GET_CHARA_TALK_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x18e0a0, int(Address args, int argCount)> _SET_CHARA_POS{}; // _SET_CHARA_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x18e0f0, int(Address args, int argCount)> _SET_CHARA_ROT{}; // _SET_CHARA_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x18e190, int(Address args, int argCount)> _GET_CHARA_ROT{}; // _GET_CHARA_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x18e200, int(Address args, int argCount)> _TURN_CHARA{}; // _TURN_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x18e260, int(Address args, int argCount)> _GET_NPC_TALK_POS{}; // _GET_NPC_TALK_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x18e350, int(Address args, int argCount)> _GET_NPC_POS{}; // _GET_NPC_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x18e450, int(Address args, int argCount)> _SET_NPC_POS{}; // _SET_NPC_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x18e550, int(Address args, int argCount)> _SET_NPC_ROT{}; // _SET_NPC_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x18e6a0, int(Address args, int argCount)> _GET_NPC_ROT{}; // _GET_NPC_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x18e7a0, int(Address args, int argCount)> _SET_NPC_SCALE{}; // _SET_NPC_SCALE__FP12RS_STACKDATAi
    inline constexpr Function<0x18e880, int(Address args, int argCount)> _GET_NPC_SCALE{}; // _GET_NPC_SCALE__FP12RS_STACKDATAi
    inline constexpr Function<0x18e920, int(Address args, int argCount)> _NPC_POS_INIT{}; // _NPC_POS_INIT__FP12RS_STACKDATAi
    inline constexpr Function<0x18e9f0, int(Address args, int argCount)> _GET_NPC_PARTS_NO{}; // _GET_NPC_PARTS_NO__FP12RS_STACKDATAi
    inline constexpr Function<0x18ea80, int(Address args, int argCount)> _SET_NPC_MOTION{}; // _SET_NPC_MOTION__FP12RS_STACKDATAi
    inline constexpr Function<0x18ebb0, int(Address args, int argCount)> _SET_NPC_ANIME{}; // _SET_NPC_ANIME__FP12RS_STACKDATAi
    inline constexpr Function<0x18ecd0, int(Address args, int argCount)> _TURN_NPC{}; // _TURN_NPC__FP12RS_STACKDATAi
    inline constexpr Function<0x18ed90, int(Address args, int argCount)> _NPC_DRAW{}; // _NPC_DRAW__FP12RS_STACKDATAi
    inline constexpr Function<0x18ee60, int(Address args, int argCount)> _NPC_DRAW_SHADOW{}; // _NPC_DRAW_SHADOW__FP12RS_STACKDATAi
    inline constexpr Function<0x18ef30, int(Address args, int argCount)> _SET_NPC_FOOT_SOUND{}; // _SET_NPC_FOOT_SOUND__FP12RS_STACKDATAi
    inline constexpr Function<0x18f020, int(Address args, int argCount)> _SET_NPC_FLOOR_ID{}; // _SET_NPC_FLOOR_ID__FP12RS_STACKDATAi
    inline constexpr Function<0x18f0a0, int(Address args, int argCount)> _NPC_STEP{}; // _NPC_STEP__FP12RS_STACKDATAi
    inline constexpr Function<0x18f0b0, int(Address args, int argCount)> _NPC_COL{}; // _NPC_COL__FP12RS_STACKDATAi
    inline constexpr Function<0x18f160, int(Address args, int argCount)> _NPC_STOP{}; // _NPC_STOP__FP12RS_STACKDATAi
    inline constexpr Function<0x18f210, int(Address args, int argCount)> _NPC_DRAW_BEFORE{}; // _NPC_DRAW_BEFORE__FP12RS_STACKDATAi
    inline constexpr Function<0x18f2b0, int(Address args, int argCount)> _INIT_NPC_CLOTH{}; // _INIT_NPC_CLOTH__FP12RS_STACKDATAi
    inline constexpr Function<0x18f330, int(Address args, int argCount)> _NPC_CLOTH_FLOOR{}; // _NPC_CLOTH_FLOOR__FP12RS_STACKDATAi
    inline constexpr Function<0x18f3b0, int(Address args, int argCount)> _NPC_CLOTH_STEP{}; // _NPC_CLOTH_STEP__FP12RS_STACKDATAi
    inline constexpr Function<0x18f480, int(Address args, int argCount)> _SET_NPC_AMBIENT{}; // _SET_NPC_AMBIENT__FP12RS_STACKDATAi
    inline constexpr Function<0x18f5f0, int(Address args, int argCount)> _SET_NPC_BODY_SIZE{}; // _SET_NPC_BODY_SIZE__FP12RS_STACKDATAi
    inline constexpr Function<0x18f6b0, int(Address args, int argCount)> _GET_NPC_BODY_SIZE{}; // _GET_NPC_BODY_SIZE__FP12RS_STACKDATAi
    inline constexpr Function<0x18f770, int(Address args, int argCount)> _NPC_PLIGHT_INIT{}; // _NPC_PLIGHT_INIT__FP12RS_STACKDATAi
    inline constexpr Function<0x18f7c0, int(Address args, int argCount)> _SET_NPC_PLIGHT{}; // _SET_NPC_PLIGHT__FP12RS_STACKDATAi
    inline constexpr Function<0x18f890, int(Address args, int argCount)> _SGET_NPC_TALK_MES{}; // _SGET_NPC_TALK_MES__FP12RS_STACKDATAi
    inline constexpr Function<0x18f910, int(Address args, int argCount)> _SSET_NPC_TALK_MES{}; // _SSET_NPC_TALK_MES__FP12RS_STACKDATAi
    inline constexpr Function<0x18f990, Pointer<ClsMes>(int windowNo)> GetMes{}; // GetMes__Fi
    inline constexpr Function<0x18f9d0, int(Address args, int argCount)> _MES_MAKE{}; // _MES_MAKE__FP12RS_STACKDATAi
    inline constexpr Function<0x18fb60, int(Address args, int argCount)> _MES_CLOSE{}; // _MES_CLOSE__FP12RS_STACKDATAi
    inline constexpr Function<0x18fbc0, int(Address args, int argCount)> _MES_NEXTPAGE{}; // _MES_NEXTPAGE__FP12RS_STACKDATAi
    inline constexpr Function<0x18fc10, int(Address args, int argCount)> _SET_MES_AUTOSET{}; // _SET_MES_AUTOSET__FP12RS_STACKDATAi
    inline constexpr Function<0x18fdd0, int(Address args, int argCount)> _SET_MES_SHIPPO{}; // _SET_MES_SHIPPO__FP12RS_STACKDATAi
    inline constexpr Function<0x18fe90, int(Address args, int argCount)> _SET_MES_POS{}; // _SET_MES_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x18ff00, int(Address args, int argCount)> _SET_MES_DRAWSPEED{}; // _SET_MES_DRAWSPEED__FP12RS_STACKDATAi
    inline constexpr Function<0x18ff70, int(Address args, int argCount)> _SET_MES_CURSOR{}; // _SET_MES_CURSOR__FP12RS_STACKDATAi
    inline constexpr Function<0x18ffe0, int(Address args, int argCount)> _SET_MES_OKURI{}; // _SET_MES_OKURI__FP12RS_STACKDATAi
    inline constexpr Function<0x190050, int(Address args, int argCount)> _SET_MES_WIN_FLAG{}; // _SET_MES_WIN_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x1900c0, int(Address args, int argCount)> _CHECK_MES_COMPLETE{}; // _CHECK_MES_COMPLETE__FP12RS_STACKDATAi
    inline constexpr Function<0x190150, int(Address args, int argCount)> _CHECK_MES_WAIT{}; // _CHECK_MES_WAIT__FP12RS_STACKDATAi
    inline constexpr Function<0x1901e0, int(Address args, int argCount)> _CHECK_MES{}; // _CHECK_MES__FP12RS_STACKDATAi
    inline constexpr Function<0x190270, int(Address args, int argCount)> _SET_MES_FUKIDASHI{}; // _SET_MES_FUKIDASHI__FP12RS_STACKDATAi
    inline constexpr Function<0x1902f0, int(Address args, int argCount)> _ITEM_GET_MES{}; // _ITEM_GET_MES__FP12RS_STACKDATAi
    inline constexpr Function<0x190390, int(Address args, int argCount)> _INIT_SYS_MES{}; // _INIT_SYS_MES__FP12RS_STACKDATAi
    inline constexpr Function<0x1903c0, int(Address args, int argCount)> _SKILL_GET_MES{}; // _SKILL_GET_MES__FP12RS_STACKDATAi
    inline constexpr Function<0x190400, int(Address args, int argCount)> _ADD_MAXITEM_MES{}; // _ADD_MAXITEM_MES__FP12RS_STACKDATAi
    inline constexpr Function<0x190450, int(Address args, int argCount)> _CHECK_COMPLETE_PARTS{}; // _CHECK_COMPLETE_PARTS__FP12RS_STACKDATAi
    inline constexpr Function<0x1904c0, int(Address args, int argCount)> _GET_EDIT_PARTS_POS{}; // _GET_EDIT_PARTS_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x1905f0, int(Address args, int argCount)> _GET_NOW_TIME{}; // _GET_NOW_TIME__FP12RS_STACKDATAi
    inline constexpr Function<0x190640, int(Address args, int argCount)> _SET_CLOCK{}; // _SET_CLOCK__FP12RS_STACKDATAi
    inline constexpr Function<0x190670, int(Address args, int argCount)> _GET_CLOCK{}; // _GET_CLOCK__FP12RS_STACKDATAi
    inline constexpr Function<0x1906b0, int(Address args, int argCount)> _SGET_CMP_EVENT{}; // _SGET_CMP_EVENT__FP12RS_STACKDATAi
    inline constexpr Function<0x190710, int(Address args, int argCount)> _SSET_CMP_EVENT{}; // _SSET_CMP_EVENT__FP12RS_STACKDATAi
    inline constexpr Function<0x190770, int(Address args, int argCount)> _SCHECK_REQUEST{}; // _SCHECK_REQUEST__FP12RS_STACKDATAi
    inline constexpr Function<0x1907d0, int(Address args, int argCount)> _CHECK_PLACE{}; // _CHECK_PLACE__FP12RS_STACKDATAi
    inline constexpr Function<0x190800, int(Address args, int argCount)> _CHECK_VILLAGER{}; // _CHECK_VILLAGER__FP12RS_STACKDATAi
    inline constexpr Function<0x190870, int(Address args, int argCount)> _DELETE_ROBO_PARTS{}; // _DELETE_ROBO_PARTS__FP12RS_STACKDATAi
    inline constexpr Function<0x1908a0, int(Address args, int argCount)> _HOBJ_FIXPARTS{}; // _HOBJ_FIXPARTS__FP12RS_STACKDATAi
    inline constexpr Function<0x1909a0, int(Address args, int argCount)> _HOBJ_EDITPARTS{}; // _HOBJ_EDITPARTS__FP12RS_STACKDATAi
    inline constexpr Function<0x190aa0, int(Address args, int argCount)> _HOBJ_INTERIORPARTS{}; // _HOBJ_INTERIORPARTS__FP12RS_STACKDATAi
    inline constexpr Function<0x190ba0, int(Address args, int argCount)> _HOBJ_CHARA{}; // _HOBJ_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x190c40, int(Address args, int argCount)> _HOBJ_BT_HOBJ{}; // _HOBJ_BT_HOBJ__FP12RS_STACKDATAi
    inline constexpr Function<0x190d70, int(Address args, int argCount)> _HOBJ_ITEM{}; // _HOBJ_ITEM__FP12RS_STACKDATAi
    inline constexpr Function<0x190df0, int(Address args, int argCount)> _OBJ_DRAW{}; // _OBJ_DRAW__FP12RS_STACKDATAi
    inline constexpr Function<0x190ea0, int(Address args, int argCount)> _SET_OBJ_POS{}; // _SET_OBJ_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x190f50, int(Address args, int argCount)> _GET_OBJ_POS{}; // _GET_OBJ_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x191010, int(Address args, int argCount)> _SET_OBJ_ROT{}; // _SET_OBJ_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x1910e0, int(Address args, int argCount)> _GET_OBJ_ROT{}; // _GET_OBJ_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x1911a0, int(Address args, int argCount)> _SET_OBJ_SCALE{}; // _SET_OBJ_SCALE__FP12RS_STACKDATAi
    inline constexpr Function<0x191240, int(Address args, int argCount)> _GET_OBJ_SCALE{}; // _GET_OBJ_SCALE__FP12RS_STACKDATAi
    inline constexpr Function<0x191300, int(Address args, int argCount)> _SYNC_OBJ_OBJ{}; // _SYNC_OBJ_OBJ__FP12RS_STACKDATAi
    inline constexpr Function<0x1913a0, int(Address args, int argCount)> _RELEASE_OBJ_OBJ{}; // _RELEASE_OBJ_OBJ__FP12RS_STACKDATAi
    inline constexpr Function<0x1913f0, int(Address args, int argCount)> _SET_OBJ_FOG{}; // _SET_OBJ_FOG__FP12RS_STACKDATAi
    inline constexpr Function<0x191490, int(Address args, int argCount)> _GET_TALKNPC_INFO_ID{}; // _GET_TALKNPC_INFO_ID__FP12RS_STACKDATAi
    inline constexpr Function<0x1914f0, int(Address args, int argCount)> _GET_TALKNPC_ID{}; // _GET_TALKNPC_ID__FP12RS_STACKDATAi
    inline constexpr Function<0x191530, int(Address args, int argCount)> _GET_TALKNPC_STATUS{}; // _GET_TALKNPC_STATUS__FP12RS_STACKDATAi
    inline constexpr Function<0x1915b0, int(Address args, int argCount)> _SET_TALK_CAMERA{}; // _SET_TALK_CAMERA__FP12RS_STACKDATAi
    inline constexpr Function<0x191810, int(Address args, int argCount)> _SET_TALK_MES{}; // _SET_TALK_MES__FP12RS_STACKDATAi
    inline constexpr Function<0x1918e0, int(Address args, int argCount)> _SET_TALK_SELECT_MES{}; // _SET_TALK_SELECT_MES__FP12RS_STACKDATAi
    inline constexpr Function<0x191930, int(Address args, int argCount)> _EVERY_TALK_EVENT{}; // _EVERY_TALK_EVENT__FP12RS_STACKDATAi
    inline constexpr Function<0x191a00, Pointer<CCamera>()> GetCamera{}; // GetCamera__Fv
    inline constexpr Function<0x191a50, int(Address args, int argCount)> _SET_CAMERA{}; // _SET_CAMERA__FP12RS_STACKDATAi
    inline constexpr Function<0x191b80, int(Address args, int argCount)> _SET_CAMERA_POS{}; // _SET_CAMERA_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x191c10, int(Address args, int argCount)> _GET_CAMERA_POS{}; // _GET_CAMERA_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x191c90, int(Address args, int argCount)> _SET_CAMERA_REF{}; // _SET_CAMERA_REF__FP12RS_STACKDATAi
    inline constexpr Function<0x191d20, int(Address args, int argCount)> _GET_CAMERA_REF{}; // _GET_CAMERA_REF__FP12RS_STACKDATAi
    inline constexpr Function<0x191da0, int(Address args, int argCount)> _SET_CAMERA_SPEED{}; // _SET_CAMERA_SPEED__FP12RS_STACKDATAi
    inline constexpr Function<0x191e00, int(Address args, int argCount)> _SET_FOLLOW_CAMERA{}; // _SET_FOLLOW_CAMERA__FP12RS_STACKDATAi
    inline constexpr Function<0x191ff0, int(Address args, int argCount)> _ADD_CAMERA_ANGLE{}; // _ADD_CAMERA_ANGLE__FP12RS_STACKDATAi
    inline constexpr Function<0x192060, int(Address args, int argCount)> _ADD_CAMERA_HEIGHT{}; // _ADD_CAMERA_HEIGHT__FP12RS_STACKDATAi
    inline constexpr Function<0x1920d0, int(Address args, int argCount)> _ADD_CAMERA_DIST{}; // _ADD_CAMERA_DIST__FP12RS_STACKDATAi
    inline constexpr Function<0x192140, int(Address args, int argCount)> _CAMERA_STEP{}; // _CAMERA_STEP__FP12RS_STACKDATAi
    inline constexpr Function<0x1921d0, int(Address args, int argCount)> _SET_PROJECTION{}; // _SET_PROJECTION__FP12RS_STACKDATAi
    inline constexpr Function<0x192200, int(Address args, int argCount)> _ITEM_GET_CAMERA{}; // _ITEM_GET_CAMERA__FP12RS_STACKDATAi
    inline constexpr Function<0x1923d0, int(Address args, int argCount)> _SET_CAMERA_ANGLE{}; // _SET_CAMERA_ANGLE__FP12RS_STACKDATAi
    inline constexpr Function<0x1925a0, int(Address args, int argCount)> _GET_CAMERA_ANGLE{}; // _GET_CAMERA_ANGLE__FP12RS_STACKDATAi
    inline constexpr Function<0x1926f0, int(Address args, int argCount)> _SET_CAMERA_ROTATE{}; // _SET_CAMERA_ROTATE__FP12RS_STACKDATAi
    inline constexpr Function<0x192840, int(Address args, int argCount)> _GET_CAMERA_ROTATE{}; // _GET_CAMERA_ROTATE__FP12RS_STACKDATAi
    inline constexpr Function<0x1928f0, int(Address args, int argCount)> _RESET_CAMERA{}; // _RESET_CAMERA__FP12RS_STACKDATAi
    inline constexpr Function<0x192930, int(Address args, int argCount)> _RESET_CAMERA_ANGLE{}; // _RESET_CAMERA_ANGLE__FP12RS_STACKDATAi
    inline constexpr Function<0x192980, int(Address args, int count2)> _SYNC_CAMERA_REF_CHARA{}; // _SYNC_CAMERA_REF_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x192a40, int(Address args, int count2)> _RELEASE_CAMERA_REF_CHARA{}; // _RELEASE_CAMERA_REF_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x192a50, int(Address args, int count2)> _SYNC_CAMERA_REF_OBJ{}; // _SYNC_CAMERA_REF_OBJ__FP12RS_STACKDATAi
    inline constexpr Function<0x192b10, int(Address args, int count2)> _RELEASE_CAMERA_REF_OBJ{}; // _RELEASE_CAMERA_REF_OBJ__FP12RS_STACKDATAi
    inline constexpr Function<0x192b20, int(Address args, int count2)> _SYNC_CAMERA_POS_OBJ{}; // _SYNC_CAMERA_POS_OBJ__FP12RS_STACKDATAi
    inline constexpr Function<0x192b60, int(Address args, int count2)> _RELEASE_CAMERA_POS_OBJ{}; // _RELEASE_CAMERA_POS_OBJ__FP12RS_STACKDATAi
    inline constexpr Function<0x192b70, int(Address args, int argCount)> _SET_CAMERA_ROLL{}; // _SET_CAMERA_ROLL__FP12RS_STACKDATAi
    inline constexpr Function<0x192be0, int(Address args, int argCount)> _GET_CAMERA_ROLL{}; // _GET_CAMERA_ROLL__FP12RS_STACKDATAi
    inline constexpr Function<0x192c40, int(Address args, int argCount)> _FADE_IN{}; // _FADE_IN__FP12RS_STACKDATAi
    inline constexpr Function<0x192d20, int(Address args, int argCount)> _FADE_OUT{}; // _FADE_OUT__FP12RS_STACKDATAi
    inline constexpr Function<0x192e00, int(Address args, int argCount)> _CHECK_FADE{}; // _CHECK_FADE__FP12RS_STACKDATAi
    inline constexpr Function<0x192e60, int(Address args, int argCount)> _INIT_SPRITE{}; // _INIT_SPRITE__FP12RS_STACKDATAi
    inline constexpr Function<0x192ea0, int(Address args, int argCount)> _DRAW_SPRITE{}; // _DRAW_SPRITE__FP12RS_STACKDATAi
    inline constexpr Function<0x192fc0, int(Address args, int argCount)> _DRAW_BG_SPRITE{}; // _DRAW_BG_SPRITE__FP12RS_STACKDATAi
    inline constexpr Function<0x1930e0, int(Address args, int argCount)> _DRAW_BACK{}; // _DRAW_BACK__FP12RS_STACKDATAi
    inline constexpr Function<0x1931b0, int(Address args, int argCount)> _DRAW_SHADOW{}; // _DRAW_SHADOW__FP12RS_STACKDATAi
    inline constexpr Function<0x1931f0, int(Address args, int argCount)> _SET_CLIP_POINT{}; // _SET_CLIP_POINT__FP12RS_STACKDATAi
    inline constexpr Function<0x193280, int(Address args, int argCount)> _DRAW_EDIT_WATER{}; // _DRAW_EDIT_WATER__FP12RS_STACKDATAi
    inline constexpr Function<0x1932e0, int(Address args, int argCount)> _DRAW_WATER_SURFACE{}; // _DRAW_WATER_SURFACE__FP12RS_STACKDATAi
    inline constexpr Function<0x1933b0, int(Address args, int argCount)> _SCREEN_FILTER{}; // _SCREEN_FILTER__FP12RS_STACKDATAi
    inline constexpr Function<0x1934d0, int(Address args, int count2)> _DRAW_THUNDER{}; // _DRAW_THUNDER__FP12RS_STACKDATAi
    inline constexpr Function<0x193500, int(Address args, int argCount)> _SET_LIGHT{}; // _SET_LIGHT__FP12RS_STACKDATAi
    inline constexpr Function<0x193690, int(Address args, int argCount)> _SET_LIGHT_COLOR{}; // _SET_LIGHT_COLOR__FP12RS_STACKDATAi
    inline constexpr Function<0x193750, int(Address args, int argCount)> _SET_AMBIENT{}; // _SET_AMBIENT__FP12RS_STACKDATAi
    inline constexpr Function<0x1937f0, int(Address args, int argCount)> _SAVE_LIGHT{}; // _SAVE_LIGHT__FP12RS_STACKDATAi
    inline constexpr Function<0x1938b0, int(Address args, int argCount)> _LOAD_LIGHT{}; // _LOAD_LIGHT__FP12RS_STACKDATAi
    inline constexpr Function<0x1939a0, int(Address args, int argCount)> _SET_DOF_LEVEL{}; // _SET_DOF_LEVEL__FP12RS_STACKDATAi
    inline constexpr Function<0x1939d0, int(Address args, int argCount)> _SP_INIT{}; // _SP_INIT__FP12RS_STACKDATAi
    inline constexpr Function<0x193a70, int(Address args, int argCount)> _SP_SET_TEX{}; // _SP_SET_TEX__FP12RS_STACKDATAi
    inline constexpr Function<0x193bc0, int(Address args, int argCount)> _SP_SET_POS{}; // _SP_SET_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x193cb0, int(Address args, int argCount)> _SP_SET_RGBA{}; // _SP_SET_RGBA__FP12RS_STACKDATAi
    inline constexpr Function<0x193d80, int(Address args, int argCount)> _SP_SET_ROT{}; // _SP_SET_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x193e20, int(Address args, int argCount)> _SP_SET_MOVE{}; // _SP_SET_MOVE__FP12RS_STACKDATAi
    inline constexpr Function<0x193ea0, int(Address args, int argCount)> _SP_DRAW{}; // _SP_DRAW__FP12RS_STACKDATAi
    inline constexpr Function<0x193f40, int(Address args, int argCount)> _INIT_DRAW_DAY{}; // _INIT_DRAW_DAY__FP12RS_STACKDATAi
    inline constexpr Function<0x193f70, int(Address args, int argCount)> _DRAW_DAY{}; // _DRAW_DAY__FP12RS_STACKDATAi
    inline constexpr Function<0x193fa0, int(Address args, int argCount)> _MAP_TITLE_OFF{}; // _MAP_TITLE_OFF__FP12RS_STACKDATAi
    inline constexpr Function<0x193fd0, int(Address args, int argCount)> _SET_WIND{}; // _SET_WIND__FP12RS_STACKDATAi
    inline constexpr Function<0x194050, int(Address args, int argCount)> _ASQ_INIT{}; // _ASQ_INIT__FP12RS_STACKDATAi
    inline constexpr Function<0x194110, int(Address args, int argCount)> _ASQ_SYNC_CHARA{}; // _ASQ_SYNC_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x1941d0, int(Address args, int argCount)> _ASQ_SET_POS{}; // _ASQ_SET_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x194250, int(Address args, int argCount)> _ASQ_MOVE{}; // _ASQ_MOVE__FP12RS_STACKDATAi
    inline constexpr Function<0x194330, int(Address args, int argCount)> _ASQ_MOVE_STEP{}; // _ASQ_MOVE_STEP__FP12RS_STACKDATAi
    inline constexpr Function<0x1943c0, int(Address args, int argCount)> _ASQ_ROT_REF{}; // _ASQ_ROT_REF__FP12RS_STACKDATAi
    inline constexpr Function<0x194450, int(Address args, int argCount)> _ASQ_ROT_ANGLE{}; // _ASQ_ROT_ANGLE__FP12RS_STACKDATAi
    inline constexpr Function<0x194510, int(Address args, int argCount)> _ASQ_CLEAR_ROT{}; // _ASQ_CLEAR_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x194560, int(Address args, int argCount)> _ASQ_WAIT_ROT{}; // _ASQ_WAIT_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x1945b0, int(Address args, int argCount)> _ASQ_ROT_MOVE{}; // _ASQ_ROT_MOVE__FP12RS_STACKDATAi
    inline constexpr Function<0x194620, int(Address args, int argCount)> _ASQ_SET_ROT{}; // _ASQ_SET_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x1946f0, int(Address args, int argCount)> _ASQ_DELAY_ROT{}; // _ASQ_DELAY_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x194770, int(Address args, int argCount)> _ASQ_MOTION_TRG{}; // _ASQ_MOTION_TRG__FP12RS_STACKDATAi
    inline constexpr Function<0x194810, int(int params, Address scriptStackData, int argCount)> asq_motion_play{}; // asq_motion_play__FiP12RS_STACKDATAi
    inline constexpr Function<0x194920, int(Address args, int argCount)> _ASQ_MOTION_PLAY{}; // _ASQ_MOTION_PLAY__FP12RS_STACKDATAi
    inline constexpr Function<0x194950, int(Address args, int argCount)> _ASQ_MOTION_STOP{}; // _ASQ_MOTION_STOP__FP12RS_STACKDATAi
    inline constexpr Function<0x194980, int(Address args, int argCount)> _ASQ_MOTION_NEXT{}; // _ASQ_MOTION_NEXT__FP12RS_STACKDATAi
    inline constexpr Function<0x1949b0, int(Address args, int argCount)> _ASQ_ANIME_TRG{}; // _ASQ_ANIME_TRG__FP12RS_STACKDATAi
    inline constexpr Function<0x194a50, int(Address args, int argCount)> _ASQ_ANIME{}; // _ASQ_ANIME__FP12RS_STACKDATAi
    inline constexpr Function<0x194b70, int(Address args, int argCount)> _ASQ_CHECK{}; // _ASQ_CHECK__FP12RS_STACKDATAi
    inline constexpr Function<0x194bf0, int(Address args, int argCount)> _OBJ_ANIME_INIT{}; // _OBJ_ANIME_INIT__FP12RS_STACKDATAi
    inline constexpr Function<0x194c70, int(Address args, int argCount)> _OBJ_ANIME{}; // _OBJ_ANIME__FP12RS_STACKDATAi
    inline constexpr Function<0x194f10, int(Address args, int argCount)> _SSET_GAME_FLAG{}; // _SSET_GAME_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x194f90, int(Address args, int argCount)> _SGET_GAME_FLAG{}; // _SGET_GAME_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x195000, int(Address args, int argCount)> _SSET_GAME_INT_FLAG{}; // _SSET_GAME_INT_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x195080, int(Address args, int argCount)> _SGET_GAME_INT_FLAG{}; // _SGET_GAME_INT_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x1950f0, int(Address args, int argCount)> _SITEM_GET{}; // _SITEM_GET__FP12RS_STACKDATAi
    inline constexpr Function<0x195160, int(Address args, int argCount)> _SSET_MAP_FLAG{}; // _SSET_MAP_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x1951c0, int(Address args, int argCount)> _SGET_MAP_FLAG{}; // _SGET_MAP_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x195220, int(Address args, int argCount)> _SET_WORK_FLAG{}; // _SET_WORK_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x195280, int(Address args, int argCount)> _GET_WORK_FLAG{}; // _GET_WORK_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x1952d0, int(Address args, int argCount)> _SITEM_CHECK{}; // _SITEM_CHECK__FP12RS_STACKDATAi
    inline constexpr Function<0x195320, int(Address args, int argCount)> _SITEM_CHECK_ALL{}; // _SITEM_CHECK_ALL__FP12RS_STACKDATAi
    inline constexpr Function<0x195370, int(Address args, int argCount)> _SGET_DUNGEON_STATUS{}; // _SGET_DUNGEON_STATUS__FP12RS_STACKDATAi
    inline constexpr Function<0x195430, int(Address args, int argCount)> _SGET_PARTY_NUM{}; // _SGET_PARTY_NUM__FP12RS_STACKDATAi
    inline constexpr Function<0x195480, int(Address args, int argCount)> _SSET_PARTY_NUM{}; // _SSET_PARTY_NUM__FP12RS_STACKDATAi
    inline constexpr Function<0x1954d0, int(Address args, int argCount)> _SSET_REQUEST_EVENT_FLAG{}; // _SSET_REQUEST_EVENT_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x195540, int(Address args, int argCount)> _SADD_VISIT_MAP{}; // _SADD_VISIT_MAP__FP12RS_STACKDATAi
    inline constexpr Function<0x195610, int(Address args, int argCount)> _SSKILL_GET{}; // _SSKILL_GET__FP12RS_STACKDATAi
    inline constexpr Function<0x195690, int(Address args, int argCount)> _SGET_EQUIP_WEAPON{}; // _SGET_EQUIP_WEAPON__FP12RS_STACKDATAi
    inline constexpr Function<0x195740, int(Address args, int argCount)> _SADD_MAXITEM{}; // _SADD_MAXITEM__FP12RS_STACKDATAi
    inline constexpr Function<0x195770, int(Address args, int argCount)> _SITEM_LOST{}; // _SITEM_LOST__FP12RS_STACKDATAi
    inline constexpr Function<0x1957d0, int(Address args, int argCount)> _SATRA_PARTS_GET{}; // _SATRA_PARTS_GET__FP12RS_STACKDATAi
    inline constexpr Function<0x195830, int(Address args, int argCount)> _SATRA_CHIP_GET{}; // _SATRA_CHIP_GET__FP12RS_STACKDATAi
    inline constexpr Function<0x195890, int(Address args, int argCount)> _SGET_REQUEST{}; // _SGET_REQUEST__FP12RS_STACKDATAi
    inline constexpr Function<0x195990, int(Address args, int argCount)> _SGET_ATRA_PARTS_NUM{}; // _SGET_ATRA_PARTS_NUM__FP12RS_STACKDATAi
    inline constexpr Function<0x195a40, int(Address args, int argCount)> _SGET_DAY{}; // _SGET_DAY__FP12RS_STACKDATAi
    inline constexpr Function<0x195a90, int(Address args, int argCount)> _SSET_TIME{}; // _SSET_TIME__FP12RS_STACKDATAi
    inline constexpr Function<0x195ad0, int(Address args, int argCount)> _SGET_TIME{}; // _SGET_TIME__FP12RS_STACKDATAi
    inline constexpr Function<0x195b20, int(Address args, int argCount)> _SADD_TIME{}; // _SADD_TIME__FP12RS_STACKDATAi
    inline constexpr Function<0x195b60, int(Address args, int argCount)> _SEQUIP_DEFAULT_WEAPON{}; // _SEQUIP_DEFAULT_WEAPON__FP12RS_STACKDATAi
    inline constexpr Function<0x195b90, int(Address args, int argCount)> _LOAD_SND_SYNC{}; // _LOAD_SND_SYNC__FP12RS_STACKDATAi
    inline constexpr Function<0x195bd0, int(Address args, int argCount)> _LOAD_SOUND_SET{}; // _LOAD_SOUND_SET__FP12RS_STACKDATAi
    inline constexpr Function<0x195c20, int(Address args, int argCount)> _LOAD_VOICE_SET{}; // _LOAD_VOICE_SET__FP12RS_STACKDATAi
    inline constexpr Function<0x195c70, int(Address args, int argCount)> _LOAD_BGM{}; // _LOAD_BGM__FP12RS_STACKDATAi
    inline constexpr Function<0x195cc0, int(Address args, int argCount)> _DELETE_BGM{}; // _DELETE_BGM__FP12RS_STACKDATAi
    inline constexpr Function<0x195cf0, int(Address args, int argCount)> _PLAY_BGM{}; // _PLAY_BGM__FP12RS_STACKDATAi
    inline constexpr Function<0x195d20, int(Address args, int argCount)> _STOP_BGM{}; // _STOP_BGM__FP12RS_STACKDATAi
    inline constexpr Function<0x195d50, int(Address args, int argCount)> _SET_BGM_VOL{}; // _SET_BGM_VOL__FP12RS_STACKDATAi
    inline constexpr Function<0x195d80, int(Address args, int argCount)> _SET_BGM_VOLF{}; // _SET_BGM_VOLF__FP12RS_STACKDATAi
    inline constexpr Function<0x195db0, int(Address args, int argCount)> _GET_BGM_VOL{}; // _GET_BGM_VOL__FP12RS_STACKDATAi
    inline constexpr Function<0x195df0, int(Address args, int argCount)> _GET_BGM_NO{}; // _GET_BGM_NO__FP12RS_STACKDATAi
    inline constexpr Function<0x195e30, int(Address args, int argCount)> _SET_OUT_BGM_NO{}; // _SET_OUT_BGM_NO__FP12RS_STACKDATAi
    inline constexpr Function<0x195e60, int(Address args, int argCount)> _GET_OUT_BGM_NO{}; // _GET_OUT_BGM_NO__FP12RS_STACKDATAi
    inline constexpr Function<0x195e90, int(Address args, int argCount)> _BGM_FADE_IN{}; // _BGM_FADE_IN__FP12RS_STACKDATAi
    inline constexpr Function<0x195f40, int(Address args, int argCount)> _BGM_FADE_OUT{}; // _BGM_FADE_OUT__FP12RS_STACKDATAi
    inline constexpr Function<0x195fc0, int(Address args, int argCount)> _CHECK_BGM_FADE{}; // _CHECK_BGM_FADE__FP12RS_STACKDATAi
    inline constexpr Function<0x196000, int(Address args, int argCount)> _PLAY_AMB_BGM{}; // _PLAY_AMB_BGM__FP12RS_STACKDATAi
    inline constexpr Function<0x196030, int(Address args, int argCount)> _STOP_AMB_BGM{}; // _STOP_AMB_BGM__FP12RS_STACKDATAi
    inline constexpr Function<0x196060, int(Address args, int argCount)> _SET_AMB_VOLF{}; // _SET_AMB_VOLF__FP12RS_STACKDATAi
    inline constexpr Function<0x196090, int(Address args, int argCount)> _PLAY_SE{}; // _PLAY_SE__FP12RS_STACKDATAi
    inline constexpr Function<0x196190, int(Address args, int argCount)> _STOP_SE{}; // _STOP_SE__FP12RS_STACKDATAi
    inline constexpr Function<0x1961d0, int(Address args, int argCount)> _SET_SE_VOL{}; // _SET_SE_VOL__FP12RS_STACKDATAi
    inline constexpr Function<0x196230, int(Address args, int argCount)> _LOAD_SPECIAL_SE{}; // _LOAD_SPECIAL_SE__FP12RS_STACKDATAi
    inline constexpr Function<0x196280, int(Address args, int argCount)> _PLAY_SPECIAL_SE{}; // _PLAY_SPECIAL_SE__FP12RS_STACKDATAi
    inline constexpr Function<0x196300, int(Address args, int argCount)> _STOP_SPECIAL_SE{}; // _STOP_SPECIAL_SE__FP12RS_STACKDATAi
    inline constexpr Function<0x196330, int(Address args, int argCount)> _SET_SPECIAL_SE_VOL{}; // _SET_SPECIAL_SE_VOL__FP12RS_STACKDATAi
    inline constexpr Function<0x196410, int(Address args, int argCount)> _SOUND_OFF_COUNT{}; // _SOUND_OFF_COUNT__FP12RS_STACKDATAi
    inline constexpr Function<0x196470, int(Address args, int argCount)> _GET_V_ARG{}; // _GET_V_ARG__FP12RS_STACKDATAi
    inline constexpr Function<0x196520, int(Address args, int argCount)> _GET_I_ARG{}; // _GET_I_ARG__FP12RS_STACKDATAi
    inline constexpr Function<0x196590, int(Address args, int argCount)> _GET_F_ARG{}; // _GET_F_ARG__FP12RS_STACKDATAi
    inline constexpr Function<0x196600, int(Address args, int argCount)> _EB_INIT{}; // _EB_INIT__FP12RS_STACKDATAi
    inline constexpr Function<0x196630, int(Address args, int argCount)> _EB_SET_MOTION{}; // _EB_SET_MOTION__FP12RS_STACKDATAi
    inline constexpr Function<0x196700, int(Address args, int argCount)> _EB_SET_KEY{}; // _EB_SET_KEY__FP12RS_STACKDATAi
    inline constexpr Function<0x1967a0, int(Address args, int argCount)> _EB_LOOP{}; // _EB_LOOP__FP12RS_STACKDATAi
    inline constexpr Function<0x1967e0, int(Address args, int argCount)> _EB_INTRO_START{}; // _EB_INTRO_START__FP12RS_STACKDATAi
    inline constexpr Function<0x196810, int(Address args, int argCount)> _EB_INTRO_LOOP{}; // _EB_INTRO_LOOP__FP12RS_STACKDATAi
    inline constexpr Function<0x196850, int(Address args, int argCount)> _EB_INTRO_END{}; // _EB_INTRO_END__FP12RS_STACKDATAi
    inline constexpr Function<0x196880, int(Address args, int argCount)> _EB_DEBUG{}; // _EB_DEBUG__FP12RS_STACKDATAi
    inline constexpr Function<0x1968b0, int(Address args, int argCount)> _EB_FINISH_SOUND{}; // _EB_FINISH_SOUND__FP12RS_STACKDATAi
    inline constexpr Function<0x196910, int(Address args, int argCount)> _LOAD_MAIN_CHARA{}; // _LOAD_MAIN_CHARA__FP12RS_STACKDATAi
    inline constexpr Function<0x1969a0, int(Address args, int argCount)> _LOAD_FISHING_DATA{}; // _LOAD_FISHING_DATA__FP12RS_STACKDATAi
    inline constexpr Function<0x196b30, int(Address args, int argCount)> _GOTO_FISHING{}; // _GOTO_FISHING__FP12RS_STACKDATAi
    inline constexpr Function<0x196c00, int(Address args, int argCount)> _INIT_FISH{}; // _INIT_FISH__FP12RS_STACKDATAi
    inline constexpr Function<0x196c80, int(Address args, int argCount)> _EXIT_FISHING{}; // _EXIT_FISHING__FP12RS_STACKDATAi
    inline constexpr Function<0x196cb0, int(Address args, int argCount)> _SET_FISHING_ESA{}; // _SET_FISHING_ESA__FP12RS_STACKDATAi
    inline constexpr Function<0x196cf0, void(Address script, Address messages, Address alloc)> EdSetEventScript{}; // EdSetEventScript__FPcPcP14CDataAlloc2<1>
    inline constexpr Function<0x196f00, void()> EdInitEventParamSimple{}; // EdInitEventParamSimple__Fv
    inline constexpr Function<0x197220, void()> EdInitEventParam{}; // EdInitEventParam__Fv
    inline constexpr Function<0x1973b0, int(int event2, Address alloc, Address script)> EdEventInit{}; // EdEventInit__FiP14CDataAlloc2<1>Pc
    inline constexpr Function<0x1976a0, int(Address script, int entry, Address alloc)> RunEvent3{}; // RunEvent__FP10CRunScriptiP14CDataAlloc2<1>
    inline constexpr Function<0x197770, int(int entry, Address alloc)> EdRunEvent{}; // EdRunEvent__FiP14CDataAlloc2<1>
    inline constexpr Function<0x1977b0, void()> EdResumeEvent{}; // EdResumeEvent__Fv
    inline constexpr Function<0x1977e0, void()> EdEventSkip{}; // EdEventSkip__Fv
    inline constexpr Function<0x197810, void()> EdEventAllClear{}; // EdEventAllClear__Fv
    inline constexpr Function<0x197a50, void()> EdEventFinish{}; // EdEventFinish__Fv
    inline constexpr Function<0x197ad0, int(Address camera2, int unused)> EdEventMode{}; // EdEventMode__FP13CCameraFollowi
    inline constexpr Function<0x1987d0, void()> EdEventNPCStep{}; // EdEventNPCStep__Fv
    inline constexpr Function<0x1989d0, void()> EdEventSpriteDraw{}; // EdEventSpriteDraw__Fv
    inline constexpr Function<0x198c70, void()> EdEventBackSpriteDraw{}; // EdEventBackSpriteDraw__Fv
    inline constexpr Function<0x198cc0, int(Address object, Address nPCharacter, int npcCount)> EdSearchNearNPC{}; // EdSearchNearNPC__FP10CCharacterP12CNPCharacteri
    inline constexpr Function<0x198f90, int(Address edTalkChara, int info)> EdTalkModeInit{}; // EdTalkModeInit__FP12CNPCharacteri
    inline constexpr Function<0x199070, Pointer<Float>()> EdNowTalkChara{}; // EdNowTalkChara__Fv
    inline constexpr Function<0x199080, int()> EdNowTalkCharaInfoID{}; // EdNowTalkCharaInfoID__Fv
    inline constexpr Function<0x199090, int(Address character2, Address cameraFollow, int edCheckViewMode, Address out)> EdTalkMode{}; // EdTalkMode__FP10CCharacterP13CCameraFollowiPi
    inline constexpr Function<0x199f50, Pointer<EdSprite>(Address self)> ED_SPRITE_construct{}; // __ct__9ED_SPRITEFv
    inline constexpr Function<0x199f90, int(Address editPartsInfo2)> CheckPartsInfo{}; // CheckPartsInfo__FP14EDITPARTS_INFO
    inline constexpr Function<0x199fd0, int(Address self, int partsNo)> CEditPartsInfo_GetPartsInfo{}; // GetPartsInfo__14CEditPartsInfoFi
    inline constexpr Function<0x19a020, int(Address self, int i)> CEditPartsInfo_CheckComplete{}; // CheckComplete__14CEditPartsInfoFi
    inline constexpr Function<0x19a0a0, void(Address self, int partsNo, int on)> CEditPartsInfo_SetCompEvent{}; // SetCompEvent__14CEditPartsInfoFii
    inline constexpr Function<0x19a100, int(Address self, int partsNo)> CEditPartsInfo_GetCompEvent{}; // GetCompEvent__14CEditPartsInfoFi
    inline constexpr Function<0x19a140, int(Address self, int request)> CEditPartsInfo_GetRequest{}; // GetRequest__14CEditPartsInfoFi
    inline constexpr Function<0x19a180, int(Address self, int fromPartsNo)> CEditPartsInfo_GetNextPartsNum{}; // GetNextPartsNum__14CEditPartsInfoFi
    inline constexpr Function<0x19a210, int(Address self, int nextParts)> CEditPartsInfo_GetNextParts{}; // GetNextParts__14CEditPartsInfoFi
    inline constexpr Function<0x19a280, void(Address self)> CEditPartsInfo_Clear{}; // Clear__14CEditPartsInfoFv
    inline constexpr Function<0x19a2c0, void(Address self, int village, Address saveData)> CEditPartsInfo_Save{}; // Save__14CEditPartsInfoFiP9CSaveData
    inline constexpr Function<0x19a3f0, void(Address self, int edNowMap, Address saveData, int reload)> CEditPartsInfo_Load{}; // Load__14CEditPartsInfoFiP9CSaveDatai
    inline constexpr Function<0x19a570, void(Address self, int village)> CEditPartsInfo_Initialize{}; // Initialize__14CEditPartsInfoFi
    inline constexpr Function<0x19a740, void(Address self, int record, Address header)> CEditPartsInfo_Initialize2{}; // Initialize__14CEditPartsInfoFiP18EPARTS_INFO_HEADER
    inline constexpr Function<0x19a7b0, void(Address self, Address out)> CMapParts_GetPosition{}; // GetPosition__9CMapPartsFPf
    inline constexpr Function<0x19a7e0, void(Address self, Address pos)> CMapParts_SetPosition{}; // SetPosition__9CMapPartsFPf
    inline constexpr Function<0x19a810, void(Address self, Float positionX, Float positionY, Float positionZ)> CMapParts_SetPosition2{}; // SetPosition__9CMapPartsFfff
    inline constexpr Function<0x19a830, void(Address self, Float rotationX, Float rotationY, Float rotationZ)> CMapParts_SetRotation{}; // SetRotation__9CMapPartsFfff
    inline constexpr Function<0x19a850, void(Address self, int turns)> CMapParts_SetRotY{}; // SetRotY__9CMapPartsFi
    inline constexpr Function<0x19a8b0, int(Address self)> CMapParts_GetRotY{}; // GetRotY__9CMapPartsFv
    inline constexpr Function<0x19a8c0, void(Address self)> CMapParts_Initialize{}; // Initialize__9CMapPartsFv
    inline constexpr Function<0x19a960, Pointer<CMapParts>(Address self)> CMapParts_construct{}; // __ct__9CMapPartsFv
    inline constexpr Function<0x19a9b0, void(Address self, Address frameName, int drawFlags)> CMapParts_FrameObjectOnOff{}; // FrameObjectOnOff__9CMapPartsFPci
    inline constexpr Function<0x19aa20, int(Address self)> CMapParts_GetWidth{}; // GetWidth__9CMapPartsFv
    inline constexpr Function<0x19aa80, int(Address self)> CMapParts_GetHeight{}; // GetHeight__9CMapPartsFv
    inline constexpr Function<0x19aae0, int(Address self, int x, int y)> CMapParts_GetInfoData{}; // GetInfoData__9CMapPartsFii
    inline constexpr Function<0x19ac40, int(Address self)> CMapParts_ChangeAltData{}; // ChangeAltData__9CMapPartsFv
    inline constexpr Function<0x19ace0, int(Address self)> CMapParts_ChangeDigData{}; // ChangeDigData__9CMapPartsFv
    inline constexpr Function<0x19ad80, int(Address self, Address boxCorners)> CMapParts_CheckBox{}; // CheckBox__9CMapPartsFP7CBoxVu0
    inline constexpr Function<0x19aec0, int(Address self, Address boxCorners)> CMapParts_CheckBox2{}; // CheckBox2__9CMapPartsFP7CBoxVu0
    inline constexpr Function<0x19b0a0, void(Address self, Address lodDistances, int drawFlags, int lod, Address out)> CMapParts_DrawLOD{}; // DrawLOD__9CMapPartsFPfiiPi
    inline constexpr Function<0x19b260, void(Address self, Float now, Address lodDistances, int drawFlags, int lod, Address out)> CMapParts_DrawParts{}; // DrawParts__9CMapPartsFfPfiiPi
    inline constexpr Function<0x19b550, void(Address self, Address camera2, Float now, Address group)> CMapParts_DrawEffect{}; // DrawEffect__9CMapPartsFP7CCamerafP12CEffectGroup
    inline constexpr Function<0x19b680, void(Address editPartsInfo2, Address names, int groundNo, int elementNo)> GetElementObjName{}; // GetElementObjName__FP14EDITPARTS_INFOPPcii
    inline constexpr Function<0x19b790, void(Address mapParts, Address fileNames, Address alloc)> LoadMapObject2{}; // LoadMapObject__FP9CMapPartsPPUiP14CDataAlloc2<1>
    inline constexpr Function<0x19b9a0, void()> LoadScript2{}; // LoadScript__Fv
    inline constexpr Function<0x19bc40, void(int interiorStartEvent, Address camera2)> RunEvent2{}; // RunEvent__FiP7CCamera
    inline constexpr Function<0x19bd00, void(int interiorSystemEvent, Address camera2)> RunSystemEvent2{}; // RunSystemEvent__FiP7CCamera
    inline constexpr Function<0x19bda0, void()> InitWorkBuffer2{}; // InitWorkBuffer__Fv
    inline constexpr Function<0x19be30, void(Float scale, Address name)> EditInInit{}; // EditInInit__FfPc
    inline constexpr Function<0x19c2b0, int()> EditInLoop{}; // EditInLoop__Fv
    inline constexpr Function<0x19d2d0, void()> MainDraw2{}; // MainDraw__Fv
    inline constexpr Function<0x19d980, void(Address camera2)> DrawWaterSurface{}; // DrawWaterSurface__FP7CCamera
    inline constexpr Function<0x19dae0, void()> StepWater{}; // StepWater__Fv
    inline constexpr Function<0x19dcf0, void()> MoveCharacter{}; // MoveCharacter__Fv
    inline constexpr Function<0x19e080, void(Address follow)> MoveCamera2{}; // MoveCamera__FP13CCameraFollow
    inline constexpr Function<0x19e1f0, Pointer<EditPartFunction>(Address pos, Address dir)> SearchMapJump{}; // SearchMapJump__FPfPf
    inline constexpr Function<0x19e2f0, void(Address chara2)> GetMapJumpPos{}; // GetMapJumpPos__FP10CCharacter
    inline constexpr Function<0x19e420, void(int door, Address pos, Address dir, Address motion2, Address kind)> GetDoorPos{}; // GetDoorPos__FiPfPfPiPi
    inline constexpr Function<0x19e520, void(Address cframe, Address camera2, Address who)> SetCameraPos{}; // SetCameraPos__FP6CFrameP7CCameraP10CCharacter
    inline constexpr Function<0x19e920, int(Address n1_Alloc, Address boxCorners)> GetCollision2{}; // GetCollision__FP6CCPolyP7CBoxVu0
    inline constexpr Function<0x19e9e0, void()> VillagerCollision2{}; // VillagerCollision__Fv
    inline constexpr Function<0x19ecb0, void()> LoadTexture2{}; // LoadTexture__Fv
    inline constexpr Function<0x19eec0, void()> LoadChara{}; // LoadChara__Fv
    inline constexpr Function<0x19eed0, void()> LoadData{}; // LoadData__Fv
    inline constexpr Function<0x19f6f0, void(Address mapParts, Address ptsPart)> LoadPTS{}; // LoadPTS__FP9CMapPartsPUi
    inline constexpr Function<0x19f930, int(int frame2, Address ptsPart, Address editPartFunction)> GetFuncPoint{}; // GetFuncPoint__FiPUiP16EPARTS_FUNC_DATA
    inline constexpr Function<0x19f9b0, void()> setTexAnim{}; // setTexAnim__Fv
    inline constexpr Function<0x19fb70, void(Address script, int size)> LoadInfo{}; // LoadInfo__FPci
    inline constexpr Function<0x19fc50, void(Address args)> CommandAMBIENT2{}; // CommandAMBIENT__FPPv
    inline constexpr Function<0x19fca0, void(Address args)> CommandLIGHT_C2{}; // CommandLIGHT_C__FPPv
    inline constexpr Function<0x19fdd0, void(Address args)> CommandFOG2{}; // CommandFOG__FPPv
    inline constexpr Function<0x19fe50, void(Address args)> CommandBG_COL2{}; // CommandBG_COL__FPPv
    inline constexpr Function<0x19fea0, void(Address args)> CommandPROJECTION{}; // CommandPROJECTION__FPPv
    inline constexpr Function<0x19fec0, void(Address unused)> CommandPEOPLE2{}; // CommandPEOPLE__FPPv
    inline constexpr Function<0x19fed0, int(Address args)> CommandCD2{}; // CommandCD__FPPv
    inline constexpr Function<0x19ff30, void(Address unused)> CommandOBJ_ANIME2{}; // CommandOBJ_ANIME__FPPv
    inline constexpr Function<0x19ff40, void(Address unused, Address unused2, Address unused3, Address unused4, Address unused5)> SetEffect{}; // SetEffect__F11EFFECT_TYPEPcPfPfPf
    inline constexpr Function<0x19ff50, void(Address args)> CommandFIRE2{}; // CommandFIRE__FPPv
    inline constexpr Function<0x19fff0, void(Address args)> CommandFLAME2{}; // CommandFLAME__FPPv
    inline constexpr Function<0x1a0090, void(Address args)> CommandBRIGHT2{}; // CommandBRIGHT__FPPv
    inline constexpr Function<0x1a0130, void(Address args)> CommandDEBUG{}; // CommandDEBUG__FPPv
    inline constexpr Function<0x1a0140, void(Address args)> CommandMOTION_PARTS2{}; // CommandMOTION_PARTS__FPPv
    inline constexpr Function<0x1a0240, void(Address args)> CommandWATER_SURFACE2{}; // CommandWATER_SURFACE__FPPv
    inline constexpr Function<0x1a03d0, void(Address args)> CommandWATER_SHAKE2{}; // CommandWATER_SHAKE__FPPv
    inline constexpr Function<0x1a0470, int(Address self, int partsNo, Float x, Float y, Float z, int turns)> CEditGround_SetMapParts{}; // SetMapParts__11CEditGroundFifffi
    inline constexpr Function<0x1a0c10, void(Address self, Float x, Float y, Float z, int dx, int dz)> CEditGround_SetRiverParts{}; // SetRiverParts__11CEditGroundFfffii
    inline constexpr Function<0x1a0fe0, void(Address self, Float x, Float y, Float z, int dx, int dz)> CEditGround_SetRoadParts{}; // SetRoadParts__11CEditGroundFfffii
    inline constexpr Function<0x1a1290, int(Address self, Address out, Address out2, Float x, Float y, Float z)> CEditGround_DeleteMapParts{}; // DeleteMapParts__11CEditGroundFPiPifff
    inline constexpr Function<0x1a16b0, int(Address self, Float x, Float y, Float z)> CEditGround_GetAreaCode{}; // GetAreaCode__11CEditGroundFfff
    inline constexpr Function<0x1a1760, Float(Address self, Float x, Float y, Float z)> CEditGround_GetAlt{}; // GetAlt__11CEditGroundFfff
    inline constexpr Function<0x1a17f0, int(Address self, Float x, Float y, Float z)> CEditGround_GetAlt_i{}; // GetAlt_i__11CEditGroundFfff
    inline constexpr Function<0x1a1880, int(Address self, int id)> CEditGround_GetPartsObject{}; // GetPartsObject__11CEditGroundFi
    inline constexpr Function<0x1a18d0, int(Address self, Float x, Float y, Float z)> CEditGround_GetPartsID{}; // GetPartsID__11CEditGroundFfff
    inline constexpr Function<0x1a1960, Pointer<CMapParts>(Address self, Float x, Float y, Float z)> CEditGround_GetParts{}; // GetParts__11CEditGroundFfff
    inline constexpr Function<0x1a19c0, int(Address self)> CEditGround_CheckEffect{}; // CheckEffect__11CEditGroundFv
    inline constexpr Function<0x1a19e0, void(Address self, int effectPart)> CEditGround_SetBuildEffect{}; // SetBuildEffect__11CEditGroundFi
    inline constexpr Function<0x1a1b20, void(Address self)> CEditGround_EffectTask{}; // EffectTask__11CEditGroundFv
    inline constexpr Function<0x1a1d00, void(Address self, Float x, Float y, Float z)> CEditGround_SetFocusParts{}; // SetFocusParts__11CEditGroundFfff
    inline constexpr Function<0x1a1e30, void(Address self, Address camera2, Float limit)> CEditGround_EditAreaClip{}; // EditAreaClip__11CEditGroundFP7CCameraf
    inline constexpr Function<0x1a26d0, int(Address self, Address r5, Address r6, int r7, Address r8)> CEditGround_GetRandomPlanePos{}; // GetRandomPlanePos__11CEditGroundFPfPA4_fiPf
    inline constexpr Function<0x1a2a90, int(Address self, Address values, int maxParts, Address boxCorners, Address box)> CEditGround_GetNearParts{}; // GetNearParts__11CEditGroundFPP9CMapPartsiP7CBoxVu0P7CBoxVu0
    inline constexpr Function<0x1a2c10, void(Address self)> CEditGround_MakePartsBox{}; // MakePartsBox__11CEditGroundFv
    inline constexpr Function<0x1a2c80, void(Address self, Address boxCorners, Float x, Float y, Float z)> CEditGround_GetPartsBox{}; // GetPartsBox__11CEditGroundFP7CBoxVu0fff
    inline constexpr Function<0x1a2d10, Pointer<EdEventPoint>(Address self, int number, Address local)> CEditGround_GetPeoplePos{}; // GetPeoplePos__11CEditGroundFiPf
    inline constexpr Function<0x1a2ea0, void(Address self)> CEditGround_DrawBaseGround{}; // DrawBaseGround__11CEditGroundFv
    inline constexpr Function<0x1a2f10, void(Address self, Float now, int category, int drawFlags, int lod, int moreDrawFlags, int moreLod)> CEditGround_Draw{}; // Draw__11CEditGroundFfiiiii
    inline constexpr Function<0x1a3150, void(Address self)> CEditGround_StepWater{}; // StepWater__11CEditGroundFv
    inline constexpr Function<0x1a3360, void(Address self, Address camera2)> CEditGround_DrawWaterSurface{}; // DrawWaterSurface__11CEditGroundFP7CCamera
    inline constexpr Function<0x1a3620, void(Address self, int category)> CEditGround_DrawWater{}; // DrawWater__11CEditGroundFi
    inline constexpr Function<0x1a3940, void(Address self, int category)> CEditGround_DrawRipple{}; // DrawRipple__11CEditGroundFi
    inline constexpr Function<0x1a3be0, void(Address self, int calc, Float shadowDepths, Float shadowDepths2)> CEditGround_DrawShadow{}; // DrawShadow__11CEditGroundFiff
    inline constexpr Function<0x1a3f30, void(Address self, int part, Address pos, Address cursor, int place, Address at2, int area)> CEditGround_DrawPartsCursor{}; // DrawPartsCursor__11CEditGroundFiPfPfiPfi
    inline constexpr Function<0x1a4610, void(Address self, Address cameraFollow, Float editNowTime, Address effectGroup)> CEditGround_DrawEffect{}; // DrawEffect__11CEditGroundFP13CCameraFollowfP12CEffectGroup
    inline constexpr Function<0x1a4780, void(Address self, Address unused)> CEditGround_Save{}; // Save__11CEditGroundFPc
    inline constexpr Function<0x1a4910, void(Address self, Address readBuffer)> CEditGround_Load{}; // Load__11CEditGroundFPc
    inline constexpr Function<0x1a4c90, void(Address self, int edNowMap, Address saveData)> CEditGround_Save2{}; // Save__11CEditGroundFiP9CSaveData
    inline constexpr Function<0x1a4e10, void(Address self, int edNowMap, Address saveData)> CEditGround_Load2{}; // Load__11CEditGroundFiP9CSaveData
    inline constexpr Function<0x1a4ee0, int(Address self, Address n1_Alloc, Float x, Float y, Float z)> CEditGround_PickUpPoly2{}; // PickUpPoly__11CEditGroundFP6CCPolyfff
    inline constexpr Function<0x1a4f50, int(Address self, Address n1_Alloc, Address box, int partsKindsOnly)> CEditGround_PickUpPoly{}; // PickUpPoly__11CEditGroundFP6CCPoly7CBoxVu0i
    inline constexpr Function<0x1a5170, int(Address self, Address n1_Alloc, Float x, Float y, Float z)> CEditGround_PickUpEditAreaPoly{}; // PickUpEditAreaPoly__11CEditGroundFP6CCPolyfff
    inline constexpr Function<0x1a5210, int(Address self, Address n1_Alloc, Address boxCorners, int which)> CEditGround_PickUpCameraPoly{}; // PickUpCameraPoly__11CEditGroundFP6CCPolyR7CBoxVu0i
    inline constexpr Function<0x1a5510, void(Address self)> CEditGround_Clear{}; // Clear__11CEditGroundFv
    inline constexpr Function<0x1a5800, void(Address self)> CEditGround_Initialize{}; // Initialize__11CEditGroundFv
    inline constexpr Function<0x1a59b0, void(Address self)> CEditGround_RemakeGrid{}; // RemakeGrid__11CEditGroundFv
    inline constexpr Function<0x1a59f0, Pointer<CEditGround>(Address self)> CEditGround_construct{}; // __ct__11CEditGroundFv
    inline constexpr Function<0x1a5ae0, Pointer<CGroundWater>(Address self)> CGroundWater_construct{}; // __ct__12CGroundWaterFv
    inline constexpr Function<0x1a5b20, int(Address editArea, Address mapParts, Float x, Float y, Float z)> CheckDelete{}; // CheckDelete__FP9CEditAreaP9CMapPartsfff
    inline constexpr Function<0x1a5cb0, void(Address self, Address pos, int width, int height)> CPartsCursor_Draw{}; // Draw__12CPartsCursorFPfii
    inline constexpr Function<0x1a5fe0, void(Address self)> CEditGround_RequestCheck{}; // RequestCheck__11CEditGroundFv
    inline constexpr Function<0x1a61e0, int(Address self, int partsNo, int area, Address intRect)> CEditGround_CheckPartsRect{}; // CheckPartsRect__11CEditGroundFiiR8CRect<i>
    inline constexpr Function<0x1a62c0, void(Address self, Address intRect, Address mapParts, int margin)> CEditGround_GetRectParts{}; // GetRectParts__11CEditGroundFP8CRect<i>P9CMapPartsi
    inline constexpr Function<0x1a6410, void(Address self, Address intRect, Address mapParts, int x, int y)> CEditGround_GetRectParts2{}; // GetRectParts__11CEditGroundFP8CRect<i>P9CMapPartsii
    inline constexpr Function<0x1a6750, void(Address self, Address intRect, Address mapParts, int turns, int h)> CEditGround_GetRectDirParts{}; // GetRectDirParts__11CEditGroundFP8CRect<i>P9CMapPartsii
    inline constexpr Function<0x1a69c0, void(Address self, Address mapPartsRow, Address requestCheckFrame)> CEditGround_NornRequest{}; // NornRequest__11CEditGroundFPA64_P9CMapParts
    inline constexpr Function<0x1a6d90, void(Address self, Address mapPartsRow, Address requestCheckFrame)> CEditGround_MatatagiRequest{}; // MatatagiRequest__11CEditGroundFPA64_P9CMapParts
    inline constexpr Function<0x1a73f0, void(Address self, Address mapPartsRow, Address requestCheckFrame)> CEditGround_QueensRequest{}; // QueensRequest__11CEditGroundFPA64_P9CMapParts
    inline constexpr Function<0x1a7890, int(Address mapParts, Address mapParts2, int turns)> CheckRot{}; // CheckRot__FP9CMapPartsP9CMapPartsi
    inline constexpr Function<0x1a7920, void(Address self, Address mapPartsRow, Address requestCheckFrame)> CEditGround_MuskaRequest{}; // MuskaRequest__11CEditGroundFPA64_P9CMapParts
    inline constexpr Function<0x1a7f40, void(Address self, Address mapPartsRow, Address requestCheckFrame)> CEditGround_YellowRequest{}; // YellowRequest__11CEditGroundFPA64_P9CMapParts
    inline constexpr Function<0x1a87e0, void(Address alloc, int spot)> FishingLoad{}; // FishingLoad__FP14CDataAlloc2<1>i
    inline constexpr Function<0x1a88f0, void(int spot, Address alloc, int textureGroup)> FishingLoadFish{}; // FishingLoadFish__FiP14CDataAlloc2<1>i
    inline constexpr Function<0x1a8dc0, Pointer<CFish>(Address self)> CFish_construct{}; // __ct__5CFishFv
    inline constexpr Function<0x1a8f50, void(int item, Address hook, int arg)> FishingLoadEsa{}; // FishingLoadEsa__FiP9CFrameVu1i
    inline constexpr Function<0x1a9010, void()> FishingDeleteEsa{}; // FishingDeleteEsa__Fv
    inline constexpr Function<0x1a9030, int()> FishingGetEsaItemNo{}; // FishingGetEsaItemNo__Fv
    inline constexpr Function<0x1a9070, void()> FishingInit{}; // FishingInit__Fv
    inline constexpr Function<0x1a90f0, void()> FishingExit{}; // FishingExit__Fv
    inline constexpr Function<0x1a9190, void(Float fishWaterLevel, Float fishWaterLevel2)> FishingSetWaterLevel{}; // FishingSetWaterLevel__Fff
    inline constexpr Function<0x1a91c0, void(Float fishGroundLevel, Float fishGroundLevel2)> FishingSetGroundLevel{}; // FishingSetGroundLevel__Fff
    inline constexpr Function<0x1a91d0, Float()> FishingGetWaterLevel{}; // FishingGetWaterLevel__Fv
    inline constexpr Function<0x1a91e0, void(Address polys, int fishPolyCount)> FishingSetCPoly{}; // FishingSetCPoly__FP6CCPolyi
    inline constexpr Function<0x1a9260, void(Address boxCorners)> FishingSetRect{}; // FishingSetRect__F7CBoxVu0
    inline constexpr Function<0x1a92a0, int(Address polys)> FishingPickUpPoly{}; // FishingPickUpPoly__FP6CCPoly
    inline constexpr Function<0x1a9460, void(Address box)> FishingInitFish{}; // FishingInitFish__F7CBoxVu0
    inline constexpr Function<0x1a9570, int(Address which)> FishingFishStatus{}; // FishingFishStatus__FPi
    inline constexpr Function<0x1a9650, void(int fish)> FishingBattleFish{}; // FishingBattleFish__Fi
    inline constexpr Function<0x1a96c0, int(int i)> FishingFishKind{}; // FishingFishKind__Fi
    inline constexpr Function<0x1a9710, void(Address info, Address alloc)> FishingBattleToAngleFish{}; // FishingBattleToAngleFish__FPUiP14CDataAlloc2<1>
    inline constexpr Function<0x1a97a0, Pointer<CFish>()> FishingGetBattleFish{}; // FishingGetBattleFish__Fv
    inline constexpr Function<0x1a97b0, void(int fish)> FishingAngleFish{}; // FishingAngleFish__Fi
    inline constexpr Function<0x1a9830, int(Address size, Address fp)> FishingGetAngleFishSize{}; // FishingGetAngleFishSize__FPiPi
    inline constexpr Function<0x1a98c0, void()> FishingInitFishStatus{}; // FishingInitFishStatus__Fv
    inline constexpr Function<0x1a9920, void()> FishingDeleteAngleFish{}; // FishingDeleteAngleFish__Fv
    inline constexpr Function<0x1a9940, void()> FishingStepFish{}; // FishingStepFish__Fv
    inline constexpr Function<0x1a9a80, void()> FishingDrawFish{}; // FishingDrawFish__Fv
    inline constexpr Function<0x1a9bc0, void(Address hookPos)> GetHookPos{}; // GetHookPos__FPf
    inline constexpr Function<0x1a9bf0, void(Address rodTop)> FishLineInit{}; // FishLineInit__FPf
    inline constexpr Function<0x1aa030, void(Address pos, Float pull)> FishLineSetUki{}; // FishLineSetUki__FPff
    inline constexpr Function<0x1aa0d0, void(Address pos, Float pull)> FishLineSetHook{}; // FishLineSetHook__FPff
    inline constexpr Function<0x1aa170, void(Float fishPull)> FishPullHook{}; // FishPullHook__Ff
    inline constexpr Function<0x1aa180, void(Address pos)> FishLineGetUki{}; // FishLineGetUki__FPf
    inline constexpr Function<0x1aa1b0, void(Address pos)> FishLineGetHook{}; // FishLineGetHook__FPf
    inline constexpr Function<0x1aa1e0, int()> FishingCheckUkiHook{}; // FishingCheckUkiHook__Fv
    inline constexpr Function<0x1aa340, void(Address rodTip, Address unused)> FishLineStep{}; // FishLineStep__FPfPf
    inline constexpr Function<0x1ab0f0, void(int drawUki)> FishLineDraw{}; // FishLineDraw__Fi
    inline constexpr Function<0x1ab740, int(Address hitPoint, Address vector, Address ray, int targetMask, Float radii)> checkCollision{}; // checkCollision__FPfPfPfif
    inline constexpr Function<0x1abb00, void(Address pos, Address name, Float scale, int x, int y, int w, int h, int alpha)> set3DCellModel2{}; // set3DCellModel__FPfPcfiiiiUc
    inline constexpr Function<0x1abc40, void(Address self)> CSHOT_draw{}; // draw__5CSHOTFv
    inline constexpr Function<0x1abd10, void(Address self)> CSHOT_step{}; // step__5CSHOTFv
    inline constexpr Function<0x1abf20, void(Address self)> CSHOT_EFFECT_Draw{}; // Draw__12CSHOT_EFFECTFv
    inline constexpr Function<0x1ac180, void(Address self)> CSHOT_EFFECT_Step{}; // Step__12CSHOT_EFFECTFv
    inline constexpr Function<0x1acb30, void(Address self)> CSHOT_EFFECT_EndEffect{}; // EndEffect__12CSHOT_EFFECTFv
    inline constexpr Function<0x1acc10, void(Address self, int dunRubyShot)> CSHOT_EFFECT_OffEffect{}; // OffEffect__12CSHOT_EFFECTFi
    inline constexpr Function<0x1acc70, int(Address self, Address shotData, Address readBuffer, int textureGroup, Address dataAlloc, int partCount)> CSHOT_EFFECT_Entry{}; // Entry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i
    inline constexpr Function<0x1ad260, int(Address self, Address shotData, Address dunCharaShotData, int textureGroup, Address dataAlloc, int partCount)> CSHOT_EFFECT_Entry2{}; // Entry2__12CSHOT_EFFECTFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i
    inline constexpr Function<0x1ad810, void(Address self, Address shotData, Address dataAlloc)> CSHOT_EFFECT_ReEntry{}; // ReEntry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTP14CDataAlloc2<1>
    inline constexpr Function<0x1add20, void(Address self, int loops)> CSHOT_EFFECT_SetLoop{}; // SetLoop__12CSHOT_EFFECTFi
    inline constexpr Function<0x1add60, int(Address self, Address out, Address out2, int userIds, int element, int power, Address parent, int steps)> CSHOT_EFFECT_Set{}; // Set__12CSHOT_EFFECTFPfPfiiiP6CFramei
    inline constexpr Function<0x1ae1c0, void(Address self, int waits)> CSHOT_EFFECT_SetWait{}; // SetWait__12CSHOT_EFFECTFi
    inline constexpr Function<0x1ae210, void(Address self)> CSHOT_EFFECT_SetNoSound{}; // SetNoSound__12CSHOT_EFFECTFv
    inline constexpr Function<0x1ae250, void(Address self, Float randomRates)> CSHOT_EFFECT_SetRandomRate{}; // SetRandomRate__12CSHOT_EFFECTFf
    inline constexpr Function<0x1ae290, void(Address self, int lifeTimes)> CSHOT_EFFECT_SetLifeTime{}; // SetLifeTime__12CSHOT_EFFECTFi
    inline constexpr Function<0x1ae2d0, void(Address self, int enemyAttrs)> CSHOT_EFFECT_SetEnemyAttr{}; // SetEnemyAttr__12CSHOT_EFFECTFi
    inline constexpr Function<0x1ae310, void(Address self, int damages)> CSHOT_EFFECT_SetDmg{}; // SetDmg__12CSHOT_EFFECTFi
    inline constexpr Function<0x1ae350, void(Address self, int attribute)> CSHOT_EFFECT_SetAttribute{}; // SetAttribute__12CSHOT_EFFECTFi
    inline constexpr Function<0x1ae380, void(Address self, int wepStatus)> CSHOT_EFFECT_SetWepStatus{}; // SetWepStatus__12CSHOT_EFFECTFi
    inline constexpr Function<0x1ae3c0, void(Address self, Address vsMonsters)> CSHOT_EFFECT_SetVsMonster{}; // SetVsMonster__12CSHOT_EFFECTFPc
    inline constexpr Function<0x1ae400, void(Address self, int userIds2)> CSHOT_EFFECT_SetUserID2{}; // SetUserID2__12CSHOT_EFFECTFi
    inline constexpr Function<0x1ae440, void(Address self)> CSHOT_EFFECT_Initialize{}; // Initialize__12CSHOT_EFFECTFv
    inline constexpr Function<0x1ae4c0, int(Address self, Address shotData, Address readBuffer, int textureGroup, Address dataAlloc, int partCount)> CSHOT_EFFECT_PACK_Entry{}; // Entry__17CSHOT_EFFECT_PACKFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i
    inline constexpr Function<0x1ae5c0, void(Address self, int userIds)> CSHOT_EFFECT_PACK_SetUserID2{}; // SetUserID2__17CSHOT_EFFECT_PACKFi
    inline constexpr Function<0x1ae610, void(Address self, int damages)> CSHOT_EFFECT_PACK_SetDmg{}; // SetDmg__17CSHOT_EFFECT_PACKFi
    inline constexpr Function<0x1ae660, void(Address self, Address position, Address direction, int power, int power2)> CSHOT_MACHINGUN_Set{}; // Set__15CSHOT_MACHINGUNFPfPfii
    inline constexpr Function<0x1ae750, void(Address self)> CSHOT_MACHINGUN_Step{}; // Step__15CSHOT_MACHINGUNFv
    inline constexpr Function<0x1ae980, void(Address self, Address pos)> CHIT_MACHINGUN_EFFECT_Set{}; // Set__21CHIT_MACHINGUN_EFFECTFPf
    inline constexpr Function<0x1aea20, void(Address self)> CHIT_MACHINGUN_EFFECT_Draw{}; // Draw__21CHIT_MACHINGUN_EFFECTFv
    inline constexpr Function<0x1aead0, void(Address self)> CHIT_MACHINGUN_EFFECT_Step{}; // Step__21CHIT_MACHINGUN_EFFECTFv
    inline constexpr Function<0x1aeb20, void(Address self, Address vector, Address direction, int power, int hitSize)> CSHOT_FIREBAR_Init{}; // Init__13CSHOT_FIREBARFPfPfii
    inline constexpr Function<0x1aed40, void(Address self, Address vector, Address direction, int hitSize, int kind)> CSHOT_FIREBAR_Set{}; // Set__13CSHOT_FIREBARFPfPfii
    inline constexpr Function<0x1aef60, void(Address self)> CSHOT_FIREBAR_Rset{}; // Rset__13CSHOT_FIREBARFv
    inline constexpr Function<0x1aefa0, void(Address self)> CSHOT_FIREBAR_Step{}; // Step__13CSHOT_FIREBARFv
    inline constexpr Function<0x1af1e0, void(Address self)> CSHOT_FIREBAR_Draw{}; // Draw__13CSHOT_FIREBARFv
    inline constexpr Function<0x1af360, void()> WaterSplash_Init{}; // WaterSplash_Init__Fv
    inline constexpr Function<0x1af3b0, int()> CheckHealingWater{}; // CheckHealingWater__Fv
    inline constexpr Function<0x1af6e0, int()> CheckHealZone{}; // CheckHealZone__Fv
    inline constexpr Function<0x1af980, void()> HealingWater{}; // HealingWater__Fv
    inline constexpr Function<0x1afae0, void()> DrawWaterLing{}; // DrawWaterLing__Fv
    inline constexpr Function<0x1afd60, void()> StepWaterLing{}; // StepWaterLing__Fv
    inline constexpr Function<0x1afe90, Float(int dunNumber, int style)> SetBattleStyle{}; // SetBattleStyle__Fii
    inline constexpr Function<0x1b0060, int(int x, int y, int number, int line, int alpha)> ValuePrint{}; // ValuePrint__FiiiiUc
    inline constexpr Function<0x1b0260, void()> BtStatusAlarmInit{}; // BtStatusAlarmInit__Fv
    inline constexpr Function<0x1b0320, void()> BtStatusAlarmAnime{}; // BtStatusAlarmAnime__Fv
    inline constexpr Function<0x1b03f0, int(int normal, Float hpMax, Float hp)> BtGetStatusPal{}; // BtGetStatusPal__Fiff
    inline constexpr Function<0x1b0470, int(int normal, Float hpMax, Float hp)> BtGetStatusPal2{}; // BtGetStatusPal2__Fiff
    inline constexpr Function<0x1b04f0, void(int dunFloorTitleStep, int dunItemSlot, int floor2)> topStatusInfo{}; // topStatusInfo__Fiii
    inline constexpr Function<0x1b1930, int(int mask)> StatusErrCheck{}; // StatusErrCheck__Fi
    inline constexpr Function<0x1b1960, int()> BtStatusErrColorSet{}; // BtStatusErrColorSet__Fv
    inline constexpr Function<0x1b1a50, void()> BtStatusErrStep{}; // BtStatusErrStep__Fv
    inline constexpr Function<0x1b1bb0, void(int statusErr)> BtSetStatusErr{}; // BtSetStatusErr__Fi
    inline constexpr Function<0x1b1d80, void(int dunFloorTitleStep)> BtStatusErrDraw{}; // BtStatusErrDraw__Fi
    inline constexpr Function<0x1b1ef0, void(Address name, int x, int y, Address name2, int slotPos, int slotPos2)> setItemToReserved{}; // setItemToReserved__FPciiPcii
    inline constexpr Function<0x1b20c0, void()> BtMapJumpCashClear{}; // BtMapJumpCashClear__Fv
    inline constexpr Function<0x1b20e0, void(Address name)> BtMapJumpLoad{}; // BtMapJumpLoad__FPc
    inline constexpr Function<0x1b27f0, void(Address pos, Address texture, Float sizes, int x, int y, int w, int h, int alphas)> BtSet3DCellModel{}; // BtSet3DCellModel__FPfP8CTexturefiiiii
    inline constexpr Function<0x1b2900, void(Address self, Address position)> CHealEffect_Set{}; // Set__11CHealEffectFPf
    inline constexpr Function<0x1b2b00, void(Address self)> CHealEffect_Step{}; // Step__11CHealEffectFv
    inline constexpr Function<0x1b2d50, void(Address self)> CHealEffect_Draw{}; // Draw__11CHealEffectFv
    inline constexpr Function<0x1b2e90, void(Address self, Address pos, Address direction, int kind, Float spread, Float fadeStep, Float fallAccel, Float speed2, int particles, Float floorY)> CHitMark_Set{}; // Set__8CHitMarkFPfPfiffffif
    inline constexpr Function<0x1b31a0, void(Address self)> CHitMark_Draw{}; // Draw__8CHitMarkFv
    inline constexpr Function<0x1b3490, void(Address self)> CHitMark_Step{}; // Step__8CHitMarkFv
    inline constexpr Function<0x1b35d0, void(Address self)> CHitMark_Initialize{}; // Initialize__8CHitMarkFv
    inline constexpr Function<0x1b3610, void(Address self)> CHitPointMark_Draw{}; // Draw__13CHitPointMarkFv
    inline constexpr Function<0x1b3710, void(Address self)> CHitPointMark_Step{}; // Step__13CHitPointMarkFv
    inline constexpr Function<0x1b3780, void()> DebugInfomationDraw{}; // DebugInfomationDraw__Fv
    inline constexpr Function<0x1b46f0, void()> DebugInfomationInit{}; // DebugInfomationInit__Fv
    inline constexpr Function<0x1b47c0, int()> DebugInfomationIF{}; // DebugInfomationIF__Fv
    inline constexpr Function<0x1b5640, void()> ClearGateKeyStack{}; // ClearGateKeyStack__Fv
    inline constexpr Function<0x1b5680, int(int keys)> SetGateKeyStack{}; // SetGateKeyStack__Fi
    inline constexpr Function<0x1b5740, int(Address files, int nameNo)> NameExchg{}; // NameExchg__FPci
    inline constexpr Function<0x1b57a0, int(Address self, Address pos, int attack, int life, Float radius, Float vecScale, int targetMask, int hitKind, int attribute, int a9)> CCollisionData_Set{}; // Set__14CCollisionDataFPfiiffiiii
    inline constexpr Function<0x1b5920, int(Address self, Address position, int userMask, Float heights)> CCollisionData_CheckHitUser{}; // CheckHitUser__14CCollisionDataFPfif
    inline constexpr Function<0x1b5ae0, void(Address self, Address vector, Float pushSpeed, Float pushDecel, int kickBackKind)> CCollisionData_SetKickBack{}; // SetKickBack__14CCollisionDataFPfffi
    inline constexpr Function<0x1b5b90, void(Address self)> CDngMessageMan_LimmitZone{}; // LimmitZone__14CDngMessageManFv
    inline constexpr Function<0x1b5c30, void(Address self, Float waterMax, Float water, Float water2)> CDngMessageMan_SetStatus_Dry{}; // SetStatus_Dry__14CDngMessageManFfff
    inline constexpr Function<0x1b5d40, void(Address self, int mesNo)> CDngMessageMan_SetSteevMes{}; // SetSteevMes__14CDngMessageManFi
    inline constexpr Function<0x1b5d90, int(Float rate, int bonus)> BattleSubWeaponDmg{}; // BattleSubWeaponDmg__Ffi
    inline constexpr Function<0x1b6300, void(Address hitValue, Address pos, int hitDmgVol, int kind, Address frame2)> HitValueEntry{}; // HitValueEntry__FP9CHitValuePfiiP6CFrame
    inline constexpr Function<0x1b6370, void(Address self, Address pos, int hitDmgVol, int kind, Address frame2)> CHitValue_EntryValue{}; // EntryValue__9CHitValueFPfiiP6CFrame
    inline constexpr Function<0x1b6560, void(Address self)> CHitValue_Draw{}; // Draw__9CHitValueFv
    inline constexpr Function<0x1b6850, void(Address self)> CHitValue_Step{}; // Step__9CHitValueFv
    inline constexpr Function<0x1b69f0, int(int attr)> GetWeaponElementAttr{}; // GetWeaponElementAttr__Fi
    inline constexpr Function<0x1b6a30, void(Address self, Address readBuffer, Address modelName, Address alloc, Address dataAlloc, Address motionInfo, int withMotions)> CMotionModel_LoadPack{}; // LoadPack__12CMotionModelFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P11MOTION_INFOi
    inline constexpr Function<0x1b6cd0, void(Address self)> CMotionModel_Step{}; // Step__12CMotionModelFv
    inline constexpr Function<0x1b6d40, void(Address self)> CMotionModel_Draw{}; // Draw__12CMotionModelFv
    inline constexpr Function<0x1b6d70, int(Address readBuffer, Address fileName, Address alloc)> LoadMDSFilePack{}; // LoadMDSFilePack__FPUiPcP14CDataAlloc2<1>
    inline constexpr Function<0x1b6e00, int(Address readBuffer, Address fileName, Address dataAlloc)> LoadCollisionFilePack{}; // LoadCollisionFilePack__FPUiPcP14CDataAlloc2<1>
    inline constexpr Function<0x1b6e80, void(Address frameVu1, Address camera2, Address posFrameName, Address refFrameName)> setCameraPassData{}; // setCameraPassData__FP9CFrameVu1P7CCameraPcPc
    inline constexpr Function<0x1b6f30, void(Address frameVu1, Address frameName, Address out)> getFramePos{}; // getFramePos__FP9CFrameVu1PcPf
    inline constexpr Function<0x1b6f80, void(Address path, int transWepNo)> makeWeaponName{}; // makeWeaponName__FPci
    inline constexpr Function<0x1b7120, void(Address path, Address imgPath, int item)> BtGetItemNamePath{}; // BtGetItemNamePath__FPcPci
    inline constexpr Function<0x1b7250, int(Address mdsPath, Address imgPath, int pathPrefixe, int kind)> BtGetWeaponNamePath2{}; // BtGetWeaponNamePath2__FPcPcii
    inline constexpr Function<0x1b73b0, void(Address text, Address file, int item)> BtGetWeaponNamePath3{}; // BtGetWeaponNamePath3__FPcPci
    inline constexpr Function<0x1b7470, void(int btAtraShortMes, int atlaNo, Address saveData, int chara2, int floor2)> getAtraToSaveData{}; // getAtraToSaveData__FiiP9CSaveDataii
    inline constexpr Function<0x1b7530, int(int item, int chara2)> createAttachVolume{}; // createAttachVolume__Fii
    inline constexpr Function<0x1b7620, void()> BtBattleMusic_Init{}; // BtBattleMusic_Init__Fv
    inline constexpr Function<0x1b7640, void()> BtBattleMusic_Stop{}; // BtBattleMusic_Stop__Fv
    inline constexpr Function<0x1b7690, void(Float nearest, Address music, Address ambience)> BtBattleMusic_Excg{}; // BtBattleMusic_Excg__FfPfPf
    inline constexpr Function<0x1b77c0, int(int floorNo)> BtGetFloorLevel{}; // BtGetFloorLevel__Fi
    inline constexpr Function<0x1b7800, void(Address self)> CWeaponElement_Initialize{}; // Initialize__14CWeaponElementFv
    inline constexpr Function<0x1b7840, void(Address self, Address anchor, Address anchor2, Float charge, int kind, Float spread)> CWeaponElement_Set{}; // Set__14CWeaponElementFPA4_fPffif
    inline constexpr Function<0x1b7940, void(Address self)> CWeaponElement_Step{}; // Step__14CWeaponElementFv
    inline constexpr Function<0x1b79f0, void(Address self)> CWeaponElement_Draw{}; // Draw__14CWeaponElementFv
    inline constexpr Function<0x1b7aa0, void(Address self, Address anchor)> CWeaponElement_Init_Holy{}; // Init_Holy__14CWeaponElementFPf
    inline constexpr Function<0x1b7de0, void(Address self)> CWeaponElement_Step_Holy{}; // Step_Holy__14CWeaponElementFv
    inline constexpr Function<0x1b8290, void(Address self)> CWeaponElement_Draw_Holy{}; // Draw_Holy__14CWeaponElementFv
    inline constexpr Function<0x1b8480, void(Address self, Address anchor)> CWeaponElement_Init_Cold{}; // Init_Cold__14CWeaponElementFPf
    inline constexpr Function<0x1b87c0, void(Address self)> CWeaponElement_Step_Cold{}; // Step_Cold__14CWeaponElementFv
    inline constexpr Function<0x1b8ca0, void(Address self)> CWeaponElement_Draw_Cold{}; // Draw_Cold__14CWeaponElementFv
    inline constexpr Function<0x1b8e90, void(Address self, Address anchor)> CWeaponElement_Init_Wind{}; // Init_Wind__14CWeaponElementFPf
    inline constexpr Function<0x1b92d0, void(Address self)> CWeaponElement_Step_Wind{}; // Step_Wind__14CWeaponElementFv
    inline constexpr Function<0x1b9880, void(Address self)> CWeaponElement_Draw_Wind{}; // Draw_Wind__14CWeaponElementFv
    inline constexpr Function<0x1b9ac0, void(Address self, Address pos)> CWeaponElement_Init_Fire{}; // Init_Fire__14CWeaponElementFPf
    inline constexpr Function<0x1b9e20, void(Address self)> CWeaponElement_Step_Fire{}; // Step_Fire__14CWeaponElementFv
    inline constexpr Function<0x1ba300, void(Address self)> CWeaponElement_Draw_Fire{}; // Draw_Fire__14CWeaponElementFv
    inline constexpr Function<0x1ba4f0, void(Address self, Address vector)> CWeaponElement_Init_Thunder{}; // Init_Thunder__14CWeaponElementFPf
    inline constexpr Function<0x1baa20, void(Address self)> CWeaponElement_Step_Thunder{}; // Step_Thunder__14CWeaponElementFv
    inline constexpr Function<0x1bad00, void(Address self)> CWeaponElement_Draw_Thunder{}; // Draw_Thunder__14CWeaponElementFv
    inline constexpr Function<0x1bb060, void()> BtSystemScriptEventInfoInit{}; // BtSystemScriptEventInfoInit__Fv
    inline constexpr Function<0x1bb200, Pointer<BtObjHandle>(int stackInt)> GetObjHDL{}; // GetObjHDL__Fi
    inline constexpr Function<0x1bb260, void(int dunNumber)> BtSystemScriptLoad{}; // BtSystemScriptLoad__Fi
    inline constexpr Function<0x1bb310, void()> BtSystemScriptInit{}; // BtSystemScriptInit__Fv
    inline constexpr Function<0x1bb5e0, void()> BtSystemScriptAfter{}; // BtSystemScriptAfter__Fv
    inline constexpr Function<0x1bb8f0, int(int event2, Address alloc)> BtSystemScriptRun{}; // BtSystemScriptRun__FiP14CDataAlloc2<1>
    inline constexpr Function<0x1bb920, void(int floor2)> BtSetMapJumpFloor{}; // BtSetMapJumpFloor__Fi
    inline constexpr Function<0x1bb930, int(Address scriptStackData)> GetStackInt2{}; // GetStackInt__FP12RS_STACKDATA
    inline constexpr Function<0x1bb980, Float(Address scriptStackData)> GetStackFloat2{}; // GetStackFloat__FP12RS_STACKDATA
    inline constexpr Function<0x1bb9b0, int(Address scriptStackData)> GetStackString2{}; // GetStackString__FP12RS_STACKDATA
    inline constexpr Function<0x1bb9c0, void(Address args, int argCount)> SetStack3{}; // SetStack__FP12RS_STACKDATAi
    inline constexpr Function<0x1bb9e0, void(Address scriptStackData, Float value)> SetStack4{}; // SetStack__FP12RS_STACKDATAf
    inline constexpr Function<0x1bba00, int(Address args, int argCount)> _GET_FLOOR_LEVEL{}; // _GET_FLOOR_LEVEL__FP12RS_STACKDATAi
    inline constexpr Function<0x1bba30, int(Address args, int argCount)> _SET_FLOOR_LEVEL{}; // _SET_FLOOR_LEVEL__FP12RS_STACKDATAi
    inline constexpr Function<0x1bba70, int(Address args, int argCount)> _GET_OLD_FLOOR_LEVEL{}; // _GET_OLD_FLOOR_LEVEL__FP12RS_STACKDATAi
    inline constexpr Function<0x1bbaa0, int(Address args, int argCount)> _GET_ACTION_MODE{}; // _GET_ACTION_MODE__FP12RS_STACKDATAi
    inline constexpr Function<0x1bbad0, int(Address args, int argCount)> _ITEM_USE_WINDOW{}; // _ITEM_USE_WINDOW__FP12RS_STACKDATAi
    inline constexpr Function<0x1bbbc0, int(Address args, int argCount)> _CHECK_EVENT_FLG{}; // _CHECK_EVENT_FLG__FP12RS_STACKDATAi
    inline constexpr Function<0x1bbc10, int(Address args, int argCount)> _SET_EVENT_FLG{}; // _SET_EVENT_FLG__FP12RS_STACKDATAi
    inline constexpr Function<0x1bbc80, int(Address args, int argCount)> _GET_OBJHDL{}; // _GET_OBJHDL__FP12RS_STACKDATAi
    inline constexpr Function<0x1bbdb0, int(Address args, int argCount)> _SET_OBJHDL_POS{}; // _SET_OBJHDL_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x1bbeb0, int(Address args, int argCount)> _SET_OBJHDL_ROT{}; // _SET_OBJHDL_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc030, int(Address args, int argCount)> _SET_OBJHDL_DRAW_FLAG{}; // _SET_OBJHDL_DRAW_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc100, int(Address args, int argCount)> _GET_OBJHDL_POS{}; // _GET_OBJHDL_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc1f0, int(Address args, int argCount)> _GET_OBJHDL_ROT{}; // _GET_OBJHDL_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc300, int(Address args, int argCount)> _SET_URA_DUNGEON{}; // _SET_URA_DUNGEON__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc320, int(Address args, int argCount)> _GET_EVENT_POS{}; // _GET_EVENT_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc380, int(Address args, int argCount)> _GET_EVENT_ROT{}; // _GET_EVENT_ROT__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc3e0, int(Address args, int argCount)> _OPEN_ENTRANCE_WINDOW{}; // _OPEN_ENTRANCE_WINDOW__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc420, int(Address args, int argCount)> _OPEN_ESCAPE_WINDOW{}; // _OPEN_ESCAPE_WINDOW__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc480, int(Address args, int argCount)> _GO_DUNGEON{}; // _GO_DUNGEON__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc4a0, int(Address args, int count2)> _SET_DUNGEON_MAP{}; // _SET_DUNGEON_MAP__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc510, int(Address args, int argCount)> _LOAD_DUNGEON_MAP2{}; // _LOAD_DUNGEON_MAP2__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc550, int(Address args, int argCount)> _LOAD_MONSTOR{}; // _LOAD_MONSTOR__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc580, int(Address args, int argCount)> _SET_RANDOM_MAP{}; // _SET_RANDOM_MAP__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc5d0, int(Address args, int argCount)> _SET_EVENT_SW{}; // _SET_EVENT_SW__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc630, int(Address args, int argCount)> _SET_MONSTOR_ID{}; // _SET_MONSTOR_ID__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc7f0, int(Address args, int argCount)> _CHK_ATRA_HAVE{}; // _CHK_ATRA_HAVE__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc880, int(Address args, int argCount)> _SET_ATRA{}; // _SET_ATRA__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc900, int(Address args, int argCount)> _SET_IBOX{}; // _SET_IBOX__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc990, int(Address args, int argCount)> _GET_NOW_USER_ID{}; // _GET_NOW_USER_ID__FP12RS_STACKDATAi
    inline constexpr Function<0x1bc9f0, int(Address args, int argCount)> _RUN_SCRIPT_NO{}; // _RUN_SCRIPT_NO__FP12RS_STACKDATAi
    inline constexpr Function<0x1bcab0, int(Address args, int argCount)> _CLEAN_MONSTOR_SCRIPT_NO{}; // _CLEAN_MONSTOR_SCRIPT_NO__FP12RS_STACKDATAi
    inline constexpr Function<0x1bcb30, int(Address args, int argCount)> _GET_NPC_OBJHDL{}; // _GET_NPC_OBJHDL__FP12RS_STACKDATAi
    inline constexpr Function<0x1bcc00, int(Address args, int argCount)> _SET_MOTION_OBJHDL{}; // _SET_MOTION_OBJHDL__FP12RS_STACKDATAi
    inline constexpr Function<0x1bcd40, int(Address args, int argCount)> _SET_NPC_ON_OFF{}; // _SET_NPC_ON_OFF__FP12RS_STACKDATAi
    inline constexpr Function<0x1bcdd0, int(Address args, int argCount)> _GET_GATEKEY_NO{}; // _GET_GATEKEY_NO__FP12RS_STACKDATAi
    inline constexpr Function<0x1bce00, int(Address args, int argCount)> _USER_WEAPON_DRAW{}; // _USER_WEAPON_DRAW__FP12RS_STACKDATAi
    inline constexpr Function<0x1bce40, int(Address args, int argCount)> _SET_MAIN_CHR2{}; // _SET_MAIN_CHR2__FP12RS_STACKDATAi
    inline constexpr Function<0x1bcee0, void(Address args, int argCount)> _RESET_MAIN_CHR{}; // _RESET_MAIN_CHR__FP12RS_STACKDATAi
    inline constexpr Function<0x1bcf30, int(Address args, int argCount)> _SET_LIMMIT_ZONE{}; // _SET_LIMMIT_ZONE__FP12RS_STACKDATAi
    inline constexpr Function<0x1bcf70, int(Address args, int argCount)> _SET_DEAD_FLAG{}; // _SET_DEAD_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x1bcfa0, int(Address args, int count2)> _ALL_DRAW_FLAG{}; // _ALL_DRAW_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x1bcfe0, int(Address args, int argCount)> _SET_FLOOR_TITLE{}; // _SET_FLOOR_TITLE__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd010, int(Address args, int argCount)> _GET_RUBY_ELEMENT{}; // _GET_RUBY_ELEMENT__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd040, int(Address args, int argCount)> _SET_RUBY_ELEMENT{}; // _SET_RUBY_ELEMENT__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd070, int(Address args, int argCount)> _SET_FLOOR_TITLE_OFF{}; // _SET_FLOOR_TITLE_OFF__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd090, int(Address args, int argCount)> _SET_RES_LIMMIT_ZONE{}; // _SET_RES_LIMMIT_ZONE__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd0e0, int(Address args, int argCount)> _CLEAR_DEAMON_SHAFT{}; // _CLEAR_DEAMON_SHAFT__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd110, int(Address args, int argCount)> _INIT_BEE{}; // _INIT_BEE__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd180, int(Address args, int argCount)> _END_BEE{}; // _END_BEE__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd1a0, int(Address args, int argCount)> _EASTKING_COMPLETE{}; // _EASTKING_COMPLETE__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd1e0, int(Address args, int argCount)> _GET_ITEM_TRAPID{}; // _GET_ITEM_TRAPID__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd230, int(Address args, int argCount)> _RESET_ITEM_TRAP{}; // _RESET_ITEM_TRAP__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd270, int(Address args, int argCount)> _BOM_SET{}; // _BOM_SET__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd370, int(Address args, int argCount)> _SET_STATUS_ERR{}; // _SET_STATUS_ERR__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd400, int(Address args, int argCount)> _CHECK_MARDAN{}; // _CHECK_MARDAN__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd440, int(Address args, int argCount)> _NO_RESET_CHARA_NO{}; // _NO_RESET_CHARA_NO__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd460, int(Address args, int argCount)> _CHECK_CHR_HELP{}; // _CHECK_CHR_HELP__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd490, int(Address args, int argCount)> _HOLD_ITEM_EVENT{}; // _HOLD_ITEM_EVENT__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd4f0, int(Address args, int argCount)> _STOP_BATTLE_BGM{}; // _STOP_BATTLE_BGM__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd520, int(Address args, int argCount)> _NO_STATUS_RECOVER{}; // _NO_STATUS_RECOVER__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd540, int(Address args, int argCount)> _SET_QUEST_DUNGEON{}; // _SET_QUEST_DUNGEON__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd5a0, int(Address args, int argCount)> _GET_MAP_CODE{}; // _GET_MAP_CODE__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd5d0, int(Address args, int argCount)> _SET_ACTIVE_ITEM_ICON{}; // _SET_ACTIVE_ITEM_ICON__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd600, int(Address args, int argCount)> _GET_ITEM_UNIT_NO{}; // _GET_ITEM_UNIT_NO__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd6f0, int(Address args, int argCount)> _SET_IBOX_ANGLE{}; // _SET_IBOX_ANGLE__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd740, int(Address args, int argCount)> _SET_IBOX_FINISH{}; // _SET_IBOX_FINISH__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd790, int(Address args, int argCount)> _GET_PIERO_ITEM{}; // _GET_PIERO_ITEM__FP12RS_STACKDATAi
    inline constexpr Function<0x1bd800, void()> AddSystemEventScript{}; // AddSystemEventScript__Fv
    inline constexpr Function<0x1bd900, void(Address self, int deepestFloors)> CDngStatusData_SetNowFloor{}; // SetNowFloor__14CDngStatusDataFi
    inline constexpr Function<0x1bd940, int(Address self, int itemId)> CDngStatusData_SearchItemIndexNo{}; // SearchItemIndexNo__14CDngStatusDataFi
    inline constexpr Function<0x1bdac0, int(Address self, int eventFlag)> CUserStatus_ChkEventFlag{}; // ChkEventFlag__11CUserStatusFi
    inline constexpr Function<0x1bdb20, void(Address self)> CUserStatus_ClearEventFlag{}; // ClearEventFlag__11CUserStatusFv
    inline constexpr Function<0x1bdb60, void(Address self, int items)> CDngStatusData_LostItem{}; // LostItem__14CDngStatusDataFi
    inline constexpr Function<0x1bdbc0, void(Address self)> CDngStatusData_LostGateKey{}; // LostGateKey__14CDngStatusDataFv
    inline constexpr Function<0x1bdcf0, int(Address self)> CDngStatusData_GetLiveUnit{}; // GetLiveUnit__14CDngStatusDataFv
    inline constexpr Function<0x1bdd40, int(Address self, int itemNo)> CDngStatusData_CheckItemGet{}; // CheckItemGet__14CDngStatusDataFi
    inline constexpr Function<0x1bded0, int(Address self, int unit)> CDngStatusData_CheckWeaponUser{}; // CheckWeaponUser__14CDngStatusDataFi
    inline constexpr Function<0x1bdf90, int(Address self, int unit)> CDngStatusData_CheckWeaponRot{}; // CheckWeaponRot__14CDngStatusDataFi
    inline constexpr Function<0x1be050, void(Address self)> CDngStatusData_ClearDeamonShaft{}; // ClearDeamonShaft__14CDngStatusDataFv
    inline constexpr Function<0x1be060, int(Address self, int items, int btItemCount)> CDngStatusData_GetItem{}; // GetItem__14CDngStatusDataFii
    inline constexpr Function<0x1be460, int(Address self, int slotItems)> CDngStatusData_CheckActItemSlot{}; // CheckActItemSlot__14CDngStatusDataFi
    inline constexpr Function<0x1be4b0, int(Address self, int weaponSlot)> CDngStatusData_CheckDefaultWeapon{}; // CheckDefaultWeapon__14CDngStatusDataFi
    inline constexpr Function<0x1be510, void(Address self, int waterStep, int amounts, Float rate)> CUserStatus_AddDrink{}; // AddDrink__11CUserStatusFisf
    inline constexpr Function<0x1be710, void(Address self, int lifeStep, int amounts, Float rate)> CUserStatus_AddNowLife{}; // AddNowLife__11CUserStatusFisf
    inline constexpr Function<0x1be890, int(Address self)> CUserStatus_CheckLife{}; // CheckLife__11CUserStatusFv
    inline constexpr Function<0x1be900, void(Address self, int lifeStep, int hp, Float rate)> CUserStatus_SetNextLife{}; // SetNextLife__11CUserStatusFisf
    inline constexpr Function<0x1bea50, void(Address self, int stopped)> CUserStatus_Step{}; // Step__11CUserStatusFi
    inline constexpr Function<0x1bede0, void(Address self)> CUserStatus_Init{}; // Init__11CUserStatusFv
    inline constexpr Function<0x1beef0, void(Address self)> CDngStatusData_SetDead{}; // SetDead__14CDngStatusDataFv
    inline constexpr Function<0x1bef10, void(Address self)> CDngStatusData_SetResLimmitZone{}; // SetResLimmitZone__14CDngStatusDataFv
    inline constexpr Function<0x1bef60, void(Address self)> CDngStatusData_InitResLimmitZone{}; // InitResLimmitZone__14CDngStatusDataFv
    inline constexpr Function<0x1bf340, void(Address self)> CDngStatusData_Initialize{}; // Initialize__14CDngStatusDataFv
    inline constexpr Function<0x1bf700, void(Address self)> CDngStatusData_AddKills{}; // AddKills__14CDngStatusDataFv
    inline constexpr Function<0x1bf740, int(Address self, int dungeon, int counts)> CDngStatusData_ChkKills{}; // ChkKills__14CDngStatusDataFii
    inline constexpr Function<0x1bf770, int(Address self, int dungeon, int counts)> CDngStatusData_GetAtraNum{}; // GetAtraNum__14CDngStatusDataFii
    inline constexpr Function<0x1bf7f0, int(Address self, int dunNumber, int counts)> CDngStatusData_GetMaxAtraNum{}; // GetMaxAtraNum__14CDngStatusDataFii
    inline constexpr Function<0x1bf870, void(Address self, int dunNumber, int floorNo, int atlaSlots)> CDngStatusData_SetGetAtra{}; // SetGetAtra__14CDngStatusDataFiii
    inline constexpr Function<0x1bf8f0, void(Address self, int dunNumber, int deepFloors, Address out)> CDngStatusData_SetCopyAtraList{}; // SetCopyAtraList__14CDngStatusDataFiiPi
    inline constexpr Function<0x1bf950, void(Address self, int chara2, int floor2, int atlaSlots)> CDngStatusData_GetAtraData{}; // GetAtraData__14CDngStatusDataFiii
    inline constexpr Function<0x1bfab0, void(int dunNumber, int btUraDungeon, Address out, Address out2)> GetPieroItem{}; // GetPieroItem__FiiPiPi
    inline constexpr Function<0x1bfef0, int(int dunNumber, int deepFloors, int place, int shifted)> PresetSmallItemNo_Get{}; // PresetSmallItemNo_Get__Fiiii
    inline constexpr Function<0x1c03c0, void(Address cells, int column, int row, int columns, int rows, Address vector)> SearchiDoPutArea{}; // SearchiDoPutArea__FP8MAPPARTSiiiiPf
    inline constexpr Function<0x1c0940, int(int dunNumber, int floorNo)> chkAtraFloor{}; // chkAtraFloor__Fii
    inline constexpr Function<0x1c09c0, void(int dunNumber)> BtAtraListMake{}; // BtAtraListMake__Fi
    inline constexpr Function<0x1c0d20, int(int dunNumber, int deepFloors, Address atlaNos)> BtAtraFloorCyoice{}; // BtAtraFloorCyoice__FiiPi
    inline constexpr Function<0x1c0fc0, int(Address dngMap, Address n1_Alloc, Address vector, Float radius, Float heightRate)> setCollisionData{}; // setCollisionData__FP11CDungeonMapP6CCPolyPfff
    inline constexpr Function<0x1c1590, Pointer<CFrame>(Address self, Address stackString)> CDungeonParts_GetSearchFrame{}; // GetSearchFrame__13CDungeonPartsFPc
    inline constexpr Function<0x1c1670, void(Address self, Address pos, Float healZoneWidth, Float healZoneDepth)> CDungeonParts_SetHealZone{}; // SetHealZone__13CDungeonPartsFPfff
    inline constexpr Function<0x1c16d0, void(Address self)> CDungeonParts_Draw{}; // Draw__13CDungeonPartsFv
    inline constexpr Function<0x1c1850, void(Address self, int cellX, int cellZ, int turns, int mapNumber)> CDungeonParts_DrawCalc{}; // DrawCalc__13CDungeonPartsFiiii
    inline constexpr Function<0x1c1ba0, void(Address self)> CDungeonParts_initalize{}; // initalize__13CDungeonPartsFv
    inline constexpr Function<0x1c1c00, void(Address self, int npc, Address packFile, int teigiPartsCount, Address pos, Address angles, int on, int motionNo, Address alloc)> CDungeonMap_SetNPC{}; // SetNPC__11CDungeonMapFiPUiiPfPfiiP14CDataAlloc2<1>
    inline constexpr Function<0x1c1e70, void(Address self)> CDungeonMap_ClearNPC_Cash{}; // ClearNPC_Cash__11CDungeonMapFv
    inline constexpr Function<0x1c1eb0, void(Address self, int npc, Float x, Float y, Float z, int drawDirs)> CDungeonMap_ReservNPC_Draw{}; // ReservNPC_Draw__11CDungeonMapFifffi
    inline constexpr Function<0x1c1f80, void(Address self)> CDungeonMap_DrawNPCDraw{}; // DrawNPCDraw__11CDungeonMapFv
    inline constexpr Function<0x1c21f0, void(Address self)> CDungeonMap_StepNPC{}; // StepNPC__11CDungeonMapFv
    inline constexpr Function<0x1c22b0, void(Address self, int npc, int motionNo)> CDungeonMap_NPCSetMotion{}; // NPCSetMotion__11CDungeonMapFii
    inline constexpr Function<0x1c22f0, void(Address self, int npc, int motionNo, Float motionOverride, int motionFlags)> CDungeonMap_NPCSetMotion2{}; // NPCSetMotion__11CDungeonMapFiifi
    inline constexpr Function<0x1c2330, int(Address self, Address stackString)> CDungeonMap_GetFrameSearch{}; // GetFrameSearch__11CDungeonMapFPc
    inline constexpr Function<0x1c23c0, void(Address self)> CDungeonMap_DrawMapFreeStyle{}; // DrawMapFreeStyle__11CDungeonMapFv
    inline constexpr Function<0x1c24c0, void(Address self, int mapNumber)> CDungeonMap_DrawMapCalc{}; // DrawMapCalc__11CDungeonMapFi
    inline constexpr Function<0x1c2690, void(Address self, Address cameraFollow, Address frameVu1)> CDungeonMap_DrawMap{}; // DrawMap__11CDungeonMapFP13CCameraFollowP9CFrameVu1
    inline constexpr Function<0x1c2fc0, void(Address self, Address camera2)> CDungeonMap_DrawBGModel{}; // DrawBGModel__11CDungeonMapFP7CCamera
    inline constexpr Function<0x1c3060, void(Address self, Address camera2)> CDungeonMap_DrawDummyModel{}; // DrawDummyModel__11CDungeonMapFP7CCamera
    inline constexpr Function<0x1c3180, void(Address self, Address vector, Float titleSpin)> CDungeonMap_DrawMiniMap{}; // DrawMiniMap__11CDungeonMapFPff
    inline constexpr Function<0x1c39c0, void(Address self, Float x, Float z)> CDungeonMap_checkMask{}; // checkMask__11CDungeonMapFff
    inline constexpr Function<0x1c3c00, void(Address self)> CDungeonMap_FlushCheckMask{}; // FlushCheckMask__11CDungeonMapFv
    inline constexpr Function<0x1c3cc0, void(Address self, Address frameVu1, Address cameraFollow)> CDungeonMap_DrawFireFreeStyle{}; // DrawFireFreeStyle__11CDungeonMapFP9CFrameVu1P13CCameraFollow
    inline constexpr Function<0x1c40c0, void(Address self, Address frameVu1, Address cameraFollow)> CDungeonMap_DrawFire{}; // DrawFire__11CDungeonMapFP9CFrameVu1P13CCameraFollow
    inline constexpr Function<0x1c4610, void(Address self, Address frameVu1)> CDungeonMap_DrawRaster{}; // DrawRaster__11CDungeonMapFP9CFrameVu1
    inline constexpr Function<0x1c4940, void(Address self, Address player, int silent)> CDungeonMap_DrawWater{}; // DrawWater__11CDungeonMapFPfi
    inline constexpr Function<0x1c4de0, void(Address self, Address viewPos)> CDungeonMap_DrawItemBox{}; // DrawItemBox__11CDungeonMapFPf
    inline constexpr Function<0x1c5100, void(Address self, Address viewPos)> CDungeonMap_DrawAtraBoll{}; // DrawAtraBoll__11CDungeonMapFPf
    inline constexpr Function<0x1c5270, int(Address self, Address n1_Alloc, Address box, int dunMoveCount)> CDungeonMap_CreateCollision{}; // CreateCollision__11CDungeonMapFP6CCPoly7CBoxVu0i
    inline constexpr Function<0x1c53c0, int(int x, int z, int width, int depth2, int randomMapCount)> buildRoom{}; // buildRoom__Fiiiii
    inline constexpr Function<0x1c5550, void()> mapPartsFilter{}; // mapPartsFilter__Fv
    inline constexpr Function<0x1c6130, void(Address buildMapCell, Address buildMapCell2)> copyMapInfo{}; // copyMapInfo__FP14BUILD_MAP_INFOP14BUILD_MAP_INFO
    inline constexpr Function<0x1c61c0, void(int room, int stackPos)> joinRoom{}; // joinRoom__Fii
    inline constexpr Function<0x1c6a40, void()> setRoomObject{}; // setRoomObject__Fv
    inline constexpr Function<0x1c6d70, void()> setRoomDivid{}; // setRoomDivid__Fv
    inline constexpr Function<0x1c72a0, void()> setUnderDungeonStart{}; // setUnderDungeonStart__Fv
    inline constexpr Function<0x1c7530, void()> setStair{}; // setStair__Fv
    inline constexpr Function<0x1c79b0, void(Address self)> CDungeonMap_initTrapCircle{}; // initTrapCircle__11CDungeonMapFv
    inline constexpr Function<0x1c79f0, Pointer<DngTrapCircle>(Address self, Address pos, Float radius)> CDungeonMap_CheckTrapCircle{}; // CheckTrapCircle__11CDungeonMapFPff
    inline constexpr Function<0x1c7ab0, void(Address self, Address pos)> CDungeonMap_SetupTrapCircle{}; // SetupTrapCircle__11CDungeonMapFPf
    inline constexpr Function<0x1c7bd0, void(Address self)> CDungeonMap_DrawTrapCircle{}; // DrawTrapCircle__11CDungeonMapFv
    inline constexpr Function<0x1c7d80, Pointer<DngTrapCircle>(Address self)> CDungeonMap_DistTrapCircle{}; // DistTrapCircle__11CDungeonMapFv
    inline constexpr Function<0x1c7e60, void(Address self)> CDungeonMap_StepTrapCircle{}; // StepTrapCircle__11CDungeonMapFv
    inline constexpr Function<0x1c7ee0, int(Address self, Address pos, Float radius)> CDungeonMap_CheckTreasureBox{}; // CheckTreasureBox__11CDungeonMapFPff
    inline constexpr Function<0x1c7fa0, int(Address self, Address pos, Float radius)> CDungeonMap_CheckAtra{}; // CheckAtra__11CDungeonMapFPff
    inline constexpr Function<0x1c8080, void(Address self, Address pos, int atlaNo)> CDungeonMap_SetAtraBoll{}; // SetAtraBoll__11CDungeonMapFPfi
    inline constexpr Function<0x1c8240, int(Address self, Address vector, int unit, int type, int itemTrap)> CDungeonMap_SetTreasureBox{}; // SetTreasureBox__11CDungeonMapFPfiii
    inline constexpr Function<0x1c8540, void(Address self, int deepFloors, int mapNumber, int keepBoxes)> CDungeonMap_buildEventData{}; // buildEventData__11CDungeonMapFiii
    inline constexpr Function<0x1c8bc0, void(Address self, Float posX, Float posY, Float z, int unit, int type)> CDungeonMap_SetMimicEvent{}; // SetMimicEvent__11CDungeonMapFfffii
    inline constexpr Function<0x1c8e50, void(Address self)> CDungeonMap_RsetMimicEvent{}; // RsetMimicEvent__11CDungeonMapFv
    inline constexpr Function<0x1c8ed0, int(Address self, Address frameVu1)> CDungeonMap_GetActiveIvent{}; // GetActiveIvent__11CDungeonMapFP9CFrameVu1
    inline constexpr Function<0x1c9020, void(Address self)> CDungeonMap_buildDummyModel{}; // buildDummyModel__11CDungeonMapFv
    inline constexpr Function<0x1c95d0, void(Address self)> CDungeonMap_GetRoomLinkInfo{}; // GetRoomLinkInfo__11CDungeonMapFv
    inline constexpr Function<0x1ca240, void(Address self)> CDungeonMap_SetUnderLoad{}; // SetUnderLoad__11CDungeonMapFv
    inline constexpr Function<0x1ca290, int(Address self, Address out, int listMax, int part, int lastPart)> CDungeonMap_CreatPartsList{}; // CreatPartsList__11CDungeonMapFPiiii
    inline constexpr Function<0x1ca480, void(Address self)> CDungeonMap_BuildCharaSpecialParts{}; // BuildCharaSpecialParts__11CDungeonMapFv
    inline constexpr Function<0x1cb230, int(Address self, int limitZone)> CDungeonMap_SetCharaDoor{}; // SetCharaDoor__11CDungeonMapFi
    inline constexpr Function<0x1cb670, void(Address self, int roomCount, int branches)> CDungeonMap_buildRandomMap{}; // buildRandomMap__11CDungeonMapFii
    inline constexpr Function<0x1cc0f0, void(Address self, Address dataAlloc)> CDungeonMap_initSubmap{}; // initSubmap__11CDungeonMapFP14CDataAlloc2<1>
    inline constexpr Function<0x1cc490, void(Address self)> CDungeonMap_initalize{}; // initalize__11CDungeonMapFv
    inline constexpr Function<0x1cc820, void(Address self, Address event2)> CDungeonEventData_Set{}; // Set__17CDungeonEventDataFP13CDungeonEvent
    inline constexpr Function<0x1cc880, int(Address self)> CDungeonEventData_CheckSwitch{}; // CheckSwitch__17CDungeonEventDataFv
    inline constexpr Function<0x1cc8d0, void(Address self)> CDungeonEventData_Stop{}; // Stop__17CDungeonEventDataFv
    inline constexpr Function<0x1cc8e0, void(Address self)> CDungeonEventData_Start{}; // Start__17CDungeonEventDataFv
    inline constexpr Function<0x1cc8f0, Pointer<CDungeonEvent>(Address self, int event2, int part)> CDungeonEventMan_SearchPartsID{}; // SearchPartsID__16CDungeonEventManFii
    inline constexpr Function<0x1cc940, Pointer<CDungeonEvent>(Address self)> CDungeonEventMan_SearchSlot{}; // SearchSlot__16CDungeonEventManFv
    inline constexpr Function<0x1cc990, void(Address self, int stackInt, int stackInt2)> CDungeonEventMan_SearchDataSwitch{}; // SearchDataSwitch__16CDungeonEventManFii
    inline constexpr Function<0x1cca60, void(Address self, int stackInt)> CDungeonEventMan_SearchItemEventHold{}; // SearchItemEventHold__16CDungeonEventManFi
    inline constexpr Function<0x1ccad0, int(Address self)> CDungeonEventMan_GetDataNum{}; // GetDataNum__16CDungeonEventManFv
    inline constexpr Function<0x1ccb30, Pointer<CDungeonEventData>(Address self)> CDungeonEventMan_SearchDataSlot{}; // SearchDataSlot__16CDungeonEventManFv
    inline constexpr Function<0x1ccba0, int(Address self, int slot)> CDungeonEventMan_CheckCollisionDataHit{}; // CheckCollisionDataHit__16CDungeonEventManFi
    inline constexpr Function<0x1cccd0, Pointer<CDungeonEventData>(Address self, Address dataSlotPos)> CDungeonEventMan_SearchDataSlotPos{}; // SearchDataSlotPos__16CDungeonEventManFPf
    inline constexpr Function<0x1ccde0, Pointer<CDungeonEventData>(Address self, Address dataSlotPos)> CDungeonEventMan_SearchDataSlotPos2{}; // SearchDataSlotPos2__16CDungeonEventManFPf
    inline constexpr Function<0x1ccf40, void(Address self, Address dngMap, int mapNumber)> CDungeonEventMan_SetupEvent{}; // SetupEvent__16CDungeonEventManFP11CDungeonMapi
    inline constexpr Function<0x1cd3c0, void(Address self, Address packFile, Address alloc)> CDranMapField_LoadModel{}; // LoadModel__13CDranMapFieldFPUiP14CDataAlloc2<1>
    inline constexpr Function<0x1cd510, int(Address self, Address n1_Alloc, int dunMoveCount, Address box)> CDranMapField_AddCollision{}; // AddCollision__13CDranMapFieldFP6CCPolyi7CBoxVu0
    inline constexpr Function<0x1cd610, void(Address self, Address mdsHeader, Address dataAlloc)> CDranMapField_LoadCollision{}; // LoadCollision__13CDranMapFieldFPUiP14CDataAlloc2<1>
    inline constexpr Function<0x1cd720, void(Address self)> CDranMapField_Draw{}; // Draw__13CDranMapFieldFv
    inline constexpr Function<0x1cd7d0, void(Address self)> CDranMapField_Step{}; // Step__13CDranMapFieldFv
    inline constexpr Function<0x1cd910, int(Address script, int skipSpace2)> skipSpace{}; // skipSpace__FPci
    inline constexpr Function<0x1cda20, int(Address script, int skipSpace2, Address teigiTag)> checkArg{}; // checkArg__FPciPi
    inline constexpr Function<0x1ce090, void(Address name)> TEIGIAnalyz{}; // TEIGIAnalyz__FPc
    inline constexpr Function<0x1ce450, void(Address pack, Address dataAlloc2)> TEIGIImgLoad{}; // TEIGIImgLoad__FPUiP14CDataAlloc2<1>
    inline constexpr Function<0x1ce9f0, void(Address pack, int floor2)> TEIGIMdsLoad{}; // TEIGIMdsLoad__FPUii
    inline constexpr Function<0x1d0d90, Pointer<WeaponData>(int index)> GetWeaponDataInfo{}; // GetWeaponDataInfo__Fi
    inline constexpr Function<0x1d0dd0, Pointer<ItemInfo>(int item)> GetCommonItemInfo{}; // GetCommonItemInfo__Fi
    inline constexpr Function<0x1d0e30, int(int item, Address out)> GetItemTypeInfo{}; // GetItemTypeInfo__FiPc
    inline constexpr Function<0x1d0e80, Pointer<UseItemData>(int item)> GetItemData{}; // GetItemData__Fi
    inline constexpr Function<0x1d0ef0, int(int item)> GetAttachData{}; // GetAttachData__Fi
    inline constexpr Function<0x1d0f50, Pointer<WeaponData>(int item)> GetWeaponData{}; // GetWeaponData__Fi
    inline constexpr Function<0x1d0fc0, int(int item)> GetCommonItemDataMsg{}; // GetCommonItemDataMsg__Fi
    inline constexpr Function<0x1d1000, int(int item)> GetCommonItemDataSystemMsg{}; // GetCommonItemDataSystemMsg__Fi
    inline constexpr Function<0x1d1030, void(int chara2, int weapon)> selectChrUnit{}; // selectChrUnit__Fii
    inline constexpr Function<0x1d13a0, void()> LoadActiveItemIcon{}; // LoadActiveItemIcon__Fv
    inline constexpr Function<0x1d13f0, void()> BtGetTreasureboxBig_Init{}; // BtGetTreasureboxBig_Init__Fv
    inline constexpr Function<0x1d1810, int()> BtGetTreasureboxBig_Loop{}; // BtGetTreasureboxBig_Loop__Fv
    inline constexpr Function<0x1d1fc0, void(int chara2)> BtGetTreasureboxSmall_Init{}; // BtGetTreasureboxSmall_Init__Fi
    inline constexpr Function<0x1d2460, int()> BtGetTreasureboxSmall_Loop{}; // BtGetTreasureboxSmall_Loop__Fv
    inline constexpr Function<0x1d2af0, void()> BtAtraGetShort_Init{}; // BtAtraGetShort_Init__Fv
    inline constexpr Function<0x1d2c70, int(int chara2, int slot)> BtAtraGetShort_Loop{}; // BtAtraGetShort_Loop__Fii
    inline constexpr Function<0x1d3290, void(int chara)> BtMiniChrSelect_Init{}; // BtMiniChrSelect_Init__Fi
    inline constexpr Function<0x1d32d0, int()> BtMiniChrSelect_Loop{}; // BtMiniChrSelect_Loop__Fv
    inline constexpr Function<0x1d3400, void()> BtMiniItemSelect{}; // BtMiniItemSelect__Fv
    inline constexpr Function<0x1d3440, int()> BtMiniItemSelect_Loop{}; // BtMiniItemSelect_Loop__Fv
    inline constexpr Function<0x1d3560, void(int item)> BtGetGateKey_Init{}; // BtGetGateKey_Init__Fi
    inline constexpr Function<0x1d36a0, int()> BtGetGateKey_Loop{}; // BtGetGateKey_Loop__Fv
    inline constexpr Function<0x1d3a70, void(int chara2, int item)> BtGetAttach_Init{}; // BtGetAttach_Init__Fii
    inline constexpr Function<0x1d3b00, int()> BtGetAttach_Loop{}; // BtGetAttach_Loop__Fv
    inline constexpr Function<0x1d3bf0, void()> BtEscape_Init{}; // BtEscape_Init__Fv
    inline constexpr Function<0x1d3d40, int()> BtEscape_Loop{}; // BtEscape_Loop__Fv
    inline constexpr Function<0x1d3ed0, void(Address file)> BtSetActiveItemModel{}; // BtSetActiveItemModel__FPUi
    inline constexpr Function<0x1d4080, void(Address vector, Address vector2, Address vector3, Float gravity, Float steps)> ParabolicInitialVector{}; // ParabolicInitialVector__FPfPfPfff
    inline constexpr Function<0x1d4100, void(Address vector, Float z, Float dunEyeYaw, Float dunEyePitch)> setShotVector{}; // setShotVector__FPffff
    inline constexpr Function<0x1d41a0, void(Address out, Float angle)> getCharacterVector{}; // getCharacterVector__FPff
    inline constexpr Function<0x1d4260, int(Address vector, Address delta)> ItemThrowStep{}; // ItemThrowStep__FPfPf
    inline constexpr Function<0x1d4540, int(Address self)> CMainItemModel_GetFreeCashNo{}; // GetFreeCashNo__14CMainItemModelFv
    inline constexpr Function<0x1d4590, int(Address self)> CMainItemModel_GetFreeModelNo{}; // GetFreeModelNo__14CMainItemModelFv
    inline constexpr Function<0x1d45e0, int(Address self, int cashItems, Address file, Address size, int size2)> CMainItemModel_SetCashModel{}; // SetCashModel__14CMainItemModelFiPUiPUii
    inline constexpr Function<0x1d4770, void(Address self, int cashe)> CMainItemModel_DeleteModel{}; // DeleteModel__14CMainItemModelFi
    inline constexpr Function<0x1d4820, int(Address self, int cashe)> CMainItemModel_SetHandModel{}; // SetHandModel__14CMainItemModelFi
    inline constexpr Function<0x1d4940, void(Address self)> CMainItemModel_AllReleasItem{}; // AllReleasItem__14CMainItemModelFv
    inline constexpr Function<0x1d49c0, void(Address self, int cashe, Address position, Address velocity)> CMainItemModel_SetThrowModel{}; // SetThrowModel__14CMainItemModelFiPfPf
    inline constexpr Function<0x1d4ad0, void(Address self)> CMainItemModel_Draw{}; // Draw__14CMainItemModelFv
    inline constexpr Function<0x1d4e20, void(Address self)> CMainItemModel_Step{}; // Step__14CMainItemModelFv
    inline constexpr Function<0x1d5340, void(Address self)> CMainItemModel_Initialize{}; // Initialize__14CMainItemModelFv
    inline constexpr Function<0x1d5430, int(Address self)> CActiveItemPack_CheckStatusType{}; // CheckStatusType__15CActiveItemPackFv
    inline constexpr Function<0x1d5580, int(int slotItem)> checkItemUsed{}; // checkItemUsed__Fi
    inline constexpr Function<0x1d56f0, void(Address dngStatusData, int itemIds)> usedActiveItem{}; // usedActiveItem__FP11CUserStatusi
    inline constexpr Function<0x1d5940, int(Address pos, int a, int b, Float scale)> SetBombEffect{}; // SetBombEffect__FPfiif
    inline constexpr Function<0x1d5b30, void(Address self, Address camera2)> CItemBombEffect_Draw{}; // Draw__15CItemBombEffectFP7CCamera
    inline constexpr Function<0x1d5eb0, void(Address self)> CItemBombEffect_Step{}; // Step__15CItemBombEffectFv
    inline constexpr Function<0x1d60a0, void(Address self, Address pos, Float scale)> CItemBombEffect_SetBomb{}; // SetBomb__15CItemBombEffectFPff
    inline constexpr Function<0x1d6160, int(Address self)> CItemBombEffect_CheckBomb{}; // CheckBomb__15CItemBombEffectFv
    inline constexpr Function<0x1d61b0, void(Address self)> CItemBombEffect_Initialize{}; // Initialize__15CItemBombEffectFv
    inline constexpr Function<0x1d61e0, void(Address self, Address camera2)> CShockWave_Draw{}; // Draw__10CShockWaveFP7CCamera
    inline constexpr Function<0x1d64e0, void(Address self)> CShockWave_Step{}; // Step__10CShockWaveFv
    inline constexpr Function<0x1d65c0, void(Address self, Address frame2, Address rootFrameName, Address tipFrameName)> CWeaponEffect_InitSet{}; // InitSet__13CWeaponEffectFP6CFramePcPc
    inline constexpr Function<0x1d6640, void(Address self, int holdFrames, Float pairFade, Float fadeFall)> CWeaponEffect_Set{}; // Set__13CWeaponEffectFiff
    inline constexpr Function<0x1d6760, void(Address self)> CWeaponEffect_Step{}; // Step__13CWeaponEffectFv
    inline constexpr Function<0x1d6940, void(Address self)> CWeaponEffect_Draw{}; // Draw__13CWeaponEffectFv
    inline constexpr Function<0x1d6be0, void(Address self)> CRandomItem_Draw{}; // Draw__11CRandomItemFv
    inline constexpr Function<0x1d6da0, void(Address self)> CRandomItem_MapSymbolDraw{}; // MapSymbolDraw__11CRandomItemFv
    inline constexpr Function<0x1d6ef0, int(Address self)> CRandomItem_checkEvent{}; // checkEvent__11CRandomItemFv
    inline constexpr Function<0x1d6f40, int(Address self)> CRandomItem_checkErr{}; // checkErr__11CRandomItemFv
    inline constexpr Function<0x1d6fa0, int(Address self)> CRandomItem_CheckPosition{}; // CheckPosition__11CRandomItemFv
    inline constexpr Function<0x1d71f0, void(Address self, Address pos, int kinds, int amounts, int itemNos)> CRandomItem_Set{}; // Set__11CRandomItemFPfiii
    inline constexpr Function<0x1d72d0, int(Address self)> CRandomItem_CheckID{}; // CheckID__11CRandomItemFv
    inline constexpr Function<0x1d7320, int(Address self, int itemNos)> CRandomItem_CheckItemNo{}; // CheckItemNo__11CRandomItemFi
    inline constexpr Function<0x1d7380, void(Address self)> CRandomItem_Step{}; // Step__11CRandomItemFv
    inline constexpr Function<0x1d74e0, void(Address self, Address model)> CStealItem_Initialize{}; // Initialize__10CStealItemFP9CFrameVu1
    inline constexpr Function<0x1d7520, void(Address self, Address dropPos, int item)> CStealItem_Set{}; // Set__10CStealItemFPfi
    inline constexpr Function<0x1d7600, void(Address self)> CStealItem_Step{}; // Step__10CStealItemFv
    inline constexpr Function<0x1d7940, void(Address self)> CStealItem_Draw{}; // Draw__10CStealItemFv
    inline constexpr Function<0x1d79e0, int(Address self)> CStealItem_checkEvent{}; // checkEvent__10CStealItemFv
    inline constexpr Function<0x1d7a40, int(Address self)> CMonstorUnit_GetMonstorNum{}; // GetMonstorNum__12CMonstorUnitFv
    inline constexpr Function<0x1d7aa0, void(Address self, Address unused)> CMonstorUnit_DrawMapSymbol{}; // DrawMapSymbol__12CMonstorUnitFPf
    inline constexpr Function<0x1d7c80, void(Address self)> CMonstorUnit_SetKey{}; // SetKey__12CMonstorUnitFv
    inline constexpr Function<0x1d7f30, int(Address self)> CMonstorUnit_CheckEventFlag2{}; // CheckEventFlag2__12CMonstorUnitFv
    inline constexpr Function<0x1d7fc0, void(Address self, Address dngMap, int setting, int setting2, int unused)> CMonstorUnit_ArrangementPos{}; // ArrangementPos__12CMonstorUnitFP11CDungeonMapiii
    inline constexpr Function<0x1d8360, void(Address self)> CMonstorUnit_AllBin2{}; // AllBin2__12CMonstorUnitFv
    inline constexpr Function<0x1d83b0, void(Address self)> CMonstorUnit_PalletSet{}; // PalletSet__12CMonstorUnitFv
    inline constexpr Function<0x1d8570, void(Address self)> CMonstorUnit_PalletStep{}; // PalletStep__12CMonstorUnitFv
    inline constexpr Function<0x1d8990, void(Address self)> CMonstorUnit_SoundCheck{}; // SoundCheck__12CMonstorUnitFv
    inline constexpr Function<0x1d8cd0, void(Address self)> CMonstorUnit_DrawMonstor{}; // DrawMonstor__12CMonstorUnitFv
    inline constexpr Function<0x1d9210, void(Address self)> CMonstorUnit_DrawMonstorCursor{}; // DrawMonstorCursor__12CMonstorUnitFv
    inline constexpr Function<0x1d92f0, void(Address pos, Address name, Float size, int x, int y, int w, int h)> set3DCellModel{}; // set3DCellModel__FPfPcfiiii
    inline constexpr Function<0x1d9420, void(Address frames, int beeCount)> InitBee{}; // InitBee__FP6CFramei
    inline constexpr Function<0x1d9590, void(Address frames, int beeCount)> DrawBee{}; // DrawBee__FP6CFramei
    inline constexpr Function<0x1d9800, void(Address self)> CMonstorUnit_DrawShadowMonstor{}; // DrawShadowMonstor__12CMonstorUnitFv
    inline constexpr Function<0x1d99a0, void(Address self)> CMonstorUnit_CheckViewLevel{}; // CheckViewLevel__12CMonstorUnitFv
    inline constexpr Function<0x1d9d60, int(Address self)> CMonstorUnit_SelectAttachi{}; // SelectAttachi__12CMonstorUnitFv
    inline constexpr Function<0x1d9f10, int(Address self)> CMonstorUnit_CheckDmg{}; // CheckDmg__12CMonstorUnitFv
    inline constexpr Function<0x1dc820, void(Address self, Address dataSlotPos, Address vector, int dunTarget)> CMonstorUnit_MoveCheck{}; // MoveCheck__12CMonstorUnitFPfPfi
    inline constexpr Function<0x1dcdd0, void(Address self)> CMonstorUnit_MoveCheck2{}; // MoveCheck2__12CMonstorUnitFv
    inline constexpr Function<0x1dd140, void(Address self)> CMonstorUnit_MoveChecMonster{}; // MoveChecMonster__12CMonstorUnitFv
    inline constexpr Function<0x1dd540, void(Address self, int stopped)> CMonstorUnit_Step{}; // Step__12CMonstorUnitFi
    inline constexpr Function<0x1df9f0, void(Address self, int uraDungeon)> CMonstorUnit_CleanViewMonstor{}; // CleanViewMonstor__12CMonstorUnitFi
    inline constexpr Function<0x1dfe90, int(Address self, int baseModel, int monstorNo, int textureGroup, Address dataAlloc)> CMonstorUnit_SetupBaseModel{}; // SetupBaseModel__12CMonstorUnitFiiiP14CDataAlloc2<1>
    inline constexpr Function<0x1e02b0, void(Address self, int baseModel, Address vector, int killEvent)> CMonstorUnit_SetupViewMonstor{}; // SetupViewMonstor__12CMonstorUnitFiPfi
    inline constexpr Function<0x1e1640, int(Address scriptStackData)> GetStackInt3{}; // GetStackInt__FP12RS_STACKDATA
    inline constexpr Function<0x1e1690, Float(Address scriptStackData)> GetStackFloat3{}; // GetStackFloat__FP12RS_STACKDATA
    inline constexpr Function<0x1e16c0, int(Address scriptStackData)> GetStackString3{}; // GetStackString__FP12RS_STACKDATA
    inline constexpr Function<0x1e16d0, void(Address args, int argCount)> SetStack5{}; // SetStack__FP12RS_STACKDATAi
    inline constexpr Function<0x1e16f0, void(Address scriptStackData, Float value)> SetStack6{}; // SetStack__FP12RS_STACKDATAf
    inline constexpr Function<0x1e1710, int(Address args, int argCount)> _SET_MOTION{}; // _SET_MOTION__FP12RS_STACKDATAi
    inline constexpr Function<0x1e1b90, int(Address args, int argCount)> _CHK_MOTION_FRM{}; // _CHK_MOTION_FRM__FP12RS_STACKDATAi
    inline constexpr Function<0x1e1c60, int(Address args, int argCount)> _GET_MOTION_FRM{}; // _GET_MOTION_FRM__FP12RS_STACKDATAi
    inline constexpr Function<0x1e1cb0, int(Address args, int argCount)> _SET_MOTION_FRM{}; // _SET_MOTION_FRM__FP12RS_STACKDATAi
    inline constexpr Function<0x1e1d00, int(Address args, int argCount)> _GET_DISTANCE{}; // _GET_DISTANCE__FP12RS_STACKDATAi
    inline constexpr Function<0x1e1df0, int(Address args, int argCount)> _GET_POSITION{}; // _GET_POSITION__FP12RS_STACKDATAi
    inline constexpr Function<0x1e1ee0, int(Address args, int argCount)> _SET_ROTATION{}; // _SET_ROTATION__FP12RS_STACKDATAi
    inline constexpr Function<0x1e20b0, int(Address args, int argCount)> _CHK_ROTATION{}; // _CHK_ROTATION__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2120, int(Address args, int argCount)> _CHK_MOVE{}; // _CHK_MOVE__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2220, int(Address args, int argCount)> _CHK_USER_INNER_PRODUCT{}; // _CHK_USER_INNER_PRODUCT__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2430, int(Address args, int argCount)> _GET_VECTOR{}; // _GET_VECTOR__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2640, int(Address args, int argCount)> _GET_DIRECTION{}; // _GET_DIRECTION__FP12RS_STACKDATAi
    inline constexpr Function<0x1e27c0, int(Address args, int argCount)> _SET_MOVE{}; // _SET_MOVE__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2920, int(Address args, int argCount)> _CHK_MOVE_INFO{}; // _CHK_MOVE_INFO__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2a60, int(Address args, int argCount)> _SET_MOVE_CANSEL{}; // _SET_MOVE_CANSEL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2aa0, int(Address args, int argCount)> _SET_ROT_CANSEL{}; // _SET_ROT_CANSEL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2ae0, int(Address args, int argCount)> _SET_POSITION{}; // _SET_POSITION__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2b70, int(Address args, int argCount)> _STATUS_SET_FALL{}; // _STATUS_SET_FALL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2bd0, int(Address args, int argCount)> _STATUS_SET_MUTEKI{}; // _STATUS_SET_MUTEKI__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2c60, int(Address args, int argCount)> _STATUS_SET_ALPHA{}; // _STATUS_SET_ALPHA__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2d20, int(Address args, int argCount)> _STATUS_CHK_ALPHA{}; // _STATUS_CHK_ALPHA__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2e30, int(Address args, int argCount)> _STATUS_SET_DEAD{}; // _STATUS_SET_DEAD__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2e80, int(Address args, int argCount)> _STATUS_SET_EVENT{}; // _STATUS_SET_EVENT__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2eb0, int(Address args, int argCount)> _RUN_SCRIPT{}; // _RUN_SCRIPT__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2ef0, int(Address args, int argCount)> _STATUS_SET_COL_OFF{}; // _STATUS_SET_COL_OFF__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2f50, int(Address args, int argCount)> _STATUS_GET_LIFE_RATE{}; // _STATUS_GET_LIFE_RATE__FP12RS_STACKDATAi
    inline constexpr Function<0x1e2fe0, int(Address args, int argCount)> _STATUS_GET_USER_VECTOR{}; // _STATUS_GET_USER_VECTOR__FP12RS_STACKDATAi
    inline constexpr Function<0x1e30f0, int(Address args, int argCount)> _STATUS_GET_HEIGHT{}; // _STATUS_GET_HEIGHT__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3140, int(Address args, int argCount)> _GET_RAND{}; // _GET_RAND__FP12RS_STACKDATAi
    inline constexpr Function<0x1e31d0, int(Address args, int argCount)> _GET_RANDF{}; // _GET_RANDF__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3260, int(Address args, int argCount)> _SIN_DEG{}; // _SIN_DEG__FP12RS_STACKDATAi
    inline constexpr Function<0x1e32c0, int(Address args, int argCount)> _COS_DEG{}; // _COS_DEG__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3320, int(Address args, int argCount)> _STATUS_SET_PALLET{}; // _STATUS_SET_PALLET__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3500, int(Address args, int argCount)> _STATUS_SET_CLIPLEVEL{}; // _STATUS_SET_CLIPLEVEL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3560, int(Address args, int argCount)> _STATUS_GET_HITDMG_VOL{}; // _STATUS_GET_HITDMG_VOL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e35b0, int(Address args, int argCount)> _STATUS_GET_MOTION_ID{}; // _STATUS_GET_MOTION_ID__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3600, int(Address args, int argCount)> _STATUS_GET_DMG_ID{}; // _STATUS_GET_DMG_ID__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3650, int(Address args, int argCount)> _STATUS_SET_LOCKON_DIST{}; // _STATUS_SET_LOCKON_DIST__FP12RS_STACKDATAi
    inline constexpr Function<0x1e36b0, int(Address args, int argCount)> _STATUS_SET_SHADOW_LEN{}; // _STATUS_SET_SHADOW_LEN__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3710, int(Address args, int argCount)> _STATUS_SET_LOCKON_TRG{}; // _STATUS_SET_LOCKON_TRG__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3840, int(Address args, int argCount)> _SET_MOV_COL{}; // _SET_MOV_COL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e39f0, int(Address args, int count2)> _SET_BODY_COL{}; // _SET_BODY_COL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3ca0, int(Address args, int count2)> _SET_BODY_COL_PARA{}; // _SET_BODY_COL_PARA__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3db0, int(Address args, int argCount)> _SET_DMG_COL{}; // _SET_DMG_COL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e3fd0, int(Address args, int argCount)> _SET_DMG_PARA{}; // _SET_DMG_PARA__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4120, int(Address args, int argCount)> _SET_SHOT{}; // _SET_SHOT__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4310, int(Address args, int argCount)> _SET_SHOT2{}; // _SET_SHOT2__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4520, int(Address args, int argCount)> _SET_SND_FRM{}; // _SET_SND_FRM__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4670, int(Address args, int argCount)> _SET_LOOP_SND{}; // _SET_LOOP_SND__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4740, int(Address args, int argCount)> _STOP_LOOP_SND{}; // _STOP_LOOP_SND__FP12RS_STACKDATAi
    inline constexpr Function<0x1e47b0, int(Address args, int argCount)> _DEL_LOOP_SND{}; // _DEL_LOOP_SND__FP12RS_STACKDATAi
    inline constexpr Function<0x1e47f0, int(Address args, int argCount)> _SET_SND_NOW{}; // _SET_SND_NOW__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4830, int(Address args, int argCount)> _STOP_SND_NOW{}; // _STOP_SND_NOW__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4870, int(Address args, int argCount)> _GET_CHR_ID{}; // _GET_CHR_ID__FP12RS_STACKDATAi
    inline constexpr Function<0x1e48a0, int(Address args, int argCount)> _GET_COL_HIT_ID{}; // _GET_COL_HIT_ID__FP12RS_STACKDATAi
    inline constexpr Function<0x1e48f0, int(Address args, int argCount)> _GET_SCRIPT_ID{}; // _GET_SCRIPT_ID__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4920, int(Address args, int argCount)> _GET_MONSTOR_POS{}; // _GET_MONSTOR_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x1e49c0, int(Address args, int argCount)> _GET_MONSTOR_FRM{}; // _GET_MONSTOR_FRM__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4a20, int(Address args, int argCount)> _SET_MONSTOR_POS{}; // _SET_MONSTOR_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4ac0, int(Address args, int argCount)> _SET_MONSTOR_MOVE{}; // _SET_MONSTOR_MOVE__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4c00, int(Address args, int argCount)> _SET_MONSTOR_LINK_MOVE{}; // _SET_MONSTOR_LINK_MOVE__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4cc0, int(Address args, int argCount)> _SET_MONSTOR_MOVE_CANSEL{}; // _SET_MONSTOR_MOVE_CANSEL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4d10, int(Address args, int argCount)> _SET_LOCKON_DIST{}; // _SET_LOCKON_DIST__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4d70, int(Address args, int argCount)> _SET_LOCKON_SW{}; // _SET_LOCKON_SW__FP12RS_STACKDATAi
    inline constexpr Function<0x1e4dd0, int(Address args, int argCount)> _SET_MONSTOR_MOTION{}; // _SET_MONSTOR_MOTION__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5190, int(Address args, int argCount)> _SET_GLOBAL_INT{}; // _SET_GLOBAL_INT__FP12RS_STACKDATAi
    inline constexpr Function<0x1e51f0, int(Address args, int argCount)> _GET_GLOBAL_INT{}; // _GET_GLOBAL_INT__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5240, int(Address args, int argCount)> _GET_OBJ_POS2{}; // _GET_OBJ_POS__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5310, int(Address args, int argCount)> _SET_ROTATION_X{}; // _SET_ROTATION_X__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5480, int(Address args, int argCount)> _LOOKAT{}; // _LOOKAT__FP12RS_STACKDATAi
    inline constexpr Function<0x1e57c0, int(Address args, int argCount)> _SET_MOTION_CHANGE_STEP{}; // _SET_MOTION_CHANGE_STEP__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5870, int(Address args, int argCount)> _GET_MONSTOR_VECTOR{}; // _GET_MONSTOR_VECTOR__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5a90, int(Address args, int argCount)> _STATUS_SET_LIFE{}; // _STATUS_SET_LIFE__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5b20, int(Address args, int argCount)> _SET_BIN2{}; // _SET_BIN2__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5b80, int(Address args, int argCount)> _SET_STATUS_CHANGE{}; // _SET_STATUS_CHANGE__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5c50, int(Address args, int argCount)> _SET_TEX_ANIME_SW{}; // _SET_TEX_ANIME_SW__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5d60, int(Address args, int argCount)> _GET_STATUS_BIN2{}; // _GET_STATUS_BIN2__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5dc0, int(Address args, int argCount)> _SET_COLLISION_WIDTH{}; // _SET_COLLISION_WIDTH__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5e20, int(Address args, int argCount)> _GET_NEAR_MONSTER{}; // _GET_NEAR_MONSTER__FP12RS_STACKDATAi
    inline constexpr Function<0x1e5fc0, int(Address args, int argCount)> _BOSS_FADE_OUT{}; // _BOSS_FADE_OUT__FP12RS_STACKDATAi
    inline constexpr Function<0x1e6010, int(Address args, int argCount)> _CHEKC_FADE_OUT{}; // _CHEKC_FADE_OUT__FP12RS_STACKDATAi
    inline constexpr Function<0x1e6050, int(Address args, int argCount)> _SET_GRAVITY{}; // _SET_GRAVITY__FP12RS_STACKDATAi
    inline constexpr Function<0x1e60b0, int(Address args, int argCount)> _SET_GUARD_FRAME{}; // _SET_GUARD_FRAME__FP12RS_STACKDATAi
    inline constexpr Function<0x1e6200, int(Address args, int argCount)> _GUARD_SEARCH{}; // _GUARD_SEARCH__FP12RS_STACKDATAi
    inline constexpr Function<0x1e6360, int(Address args, int argCount)> _GET_MOVE_VEC{}; // _GET_MOVE_VEC__FP12RS_STACKDATAi
    inline constexpr Function<0x1e63c0, int(Address args, int argCount)> _PUSH_IGLOBAL{}; // _PUSH_IGLOBAL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e6460, int(Address args, int argCount)> _POP_IGLOBAL{}; // _POP_IGLOBAL__FP12RS_STACKDATAi
    inline constexpr Function<0x1e64f0, int(Address args, int argCount)> _GET_USER_STATUS{}; // _GET_USER_STATUS__FP12RS_STACKDATAi
    inline constexpr Function<0x1e6570, int(Address args, int argCount)> _SET_REFERENCE{}; // _SET_REFERENCE__FP12RS_STACKDATAi
    inline constexpr Function<0x1e6630, int(Address args, int argCount)> _DEL_REFERENCE{}; // _DEL_REFERENCE__FP12RS_STACKDATAi
    inline constexpr Function<0x1e6690, int(Address args, int argCount)> _SET_SHADOW_FLAG{}; // _SET_SHADOW_FLAG__FP12RS_STACKDATAi
    inline constexpr Function<0x1e66f0, void(Address runScript, Address program, Address dataAlloc2)> BtSetEventScript{}; // BtSetEventScript__FP10CRunScriptPcP14CDataAlloc2<1>
    inline constexpr Function<0x1e67a0, void()> BtSetEventExtendTable{}; // BtSetEventExtendTable__Fv
    inline constexpr Function<0x1e68d0, Pointer<uint16_t>(int shopId)> GetItemShopList{}; // GetItemShopList__Fi
    inline constexpr Function<0x1e68f0, void(Address shopListItem)> InitShopItemListData{}; // InitShopItemListData__FP13SHOP_ITEMLIST
    inline constexpr Function<0x1e6930, void(Address self, int slot, int cell, int item, Address iconData, Float x, Float y, int toBag)> ShopIconMove_IconMoveTarSet{}; // IconMoveTarSet__12ShopIconMoveFiiiP13MENU_ITEMDATAffi
    inline constexpr Function<0x1e69a0, void(Address self, int shopNoInput, int atOnce)> ShopIconMove_IconAutoMove{}; // IconAutoMove__12ShopIconMoveFii
    inline constexpr Function<0x1e6e00, void(Address self)> ShopIconMove_IconAutoMoveDraw{}; // IconAutoMoveDraw__12ShopIconMoveFv
    inline constexpr Function<0x1e6ef0, int(int item, int sold)> GetItemMoney{}; // GetItemMoney__Fii
    inline constexpr Function<0x1e6f40, void(Address params, int edMenuShop, int readBuffer)> ShopNoInput{}; // ShopNoInput__FPiii
    inline constexpr Function<0x1e6fd0, void()> InitAllHaveData{}; // InitAllHaveData__Fv
    inline constexpr Function<0x1e7020, int()> CommonShopLoop{}; // CommonShopLoop__Fv
    inline constexpr Function<0x1e7080, void(int townNo, int shopId)> ShopPolySetInit{}; // ShopPolySetInit__Fii
    inline constexpr Function<0x1e71d0, void(int phase, int talkPhase)> SetItemShopTalkMode{}; // SetItemShopTalkMode__Fii
    inline constexpr Function<0x1e7220, void(Address numbers, Address kinds, int iconCount, int startX, int y, int z, int alpha, int stepFrames)> ShopIconDraw{}; // ShopIconDraw__FPsPUciiiiii
    inline constexpr Function<0x1e7320, void(int alpha)> ChargeShopLRDraw{}; // ChargeShopLRDraw__Fi
    inline constexpr Function<0x1e74d0, void(int x, int y, int cursor, int goodsFirstRow, int place, int space, int alpha)> ShopCurDraw{}; // ShopCurDraw__Fiiiiiii
    inline constexpr Function<0x1e77d0, void(int x, int y, int second, int alpha)> DrawShopIcon{}; // DrawShopIcon__Fiiii
    inline constexpr Function<0x1e7840, int(int item)> IsEnableCharge{}; // IsEnableCharge__Fi
    inline constexpr Function<0x1e7950, void(Address params, int shopId, int initArg)> ShopMenuInit{}; // ShopMenuInit__FPiii
    inline constexpr Function<0x1e7ba0, void()> ShopMenuExit{}; // ShopMenuExit__Fv
    inline constexpr Function<0x1e7cd0, void()> ShopTextureLoadFix{}; // ShopTextureLoadFix__Fv
    inline constexpr Function<0x1e7ea0, void()> ShopFadeoutDraw{}; // ShopFadeoutDraw__Fv
    inline constexpr Function<0x1e7fa0, void(int townNo, int shopId)> ShopPersonReadStart{}; // ShopPersonReadStart__Fii
    inline constexpr Function<0x1e8040, int(int townNo, int shopId)> ShopPersonBuild{}; // ShopPersonBuild__Fii
    inline constexpr Function<0x1e82b0, void()> LocalShopPersonDraw{}; // LocalShopPersonDraw__Fv
    inline constexpr Function<0x1e8370, void(int shopId)> ShopPersonDraw{}; // ShopPersonDraw__Fi
    inline constexpr Function<0x1e83b0, void(int pose)> ShopMasterVectorSet{}; // ShopMasterVectorSet__Fi
    inline constexpr Function<0x1e8490, void(Address params, int shopId, int readBuffer)> InitChargeShop{}; // InitChargeShop__FPiii
    inline constexpr Function<0x1e8620, void()> ChargeShopLimmitCheck{}; // ChargeShopLimmitCheck__Fv
    inline constexpr Function<0x1e88a0, void()> ExitChargeShop{}; // ExitChargeShop__Fv
    inline constexpr Function<0x1e88c0, int()> ChargeShopLoop{}; // ChargeShopLoop__Fv
    inline constexpr Function<0x1e8910, int()> ChargeShopKey{}; // ChargeShopKey__Fv
    inline constexpr Function<0x1e9ee0, int()> ChargeSelectKey{}; // ChargeSelectKey__Fv
    inline constexpr Function<0x1ea7a0, void()> DrawChargeShop{}; // DrawChargeShop__Fv
    inline constexpr Function<0x1ead50, void(int number, int x, int y, int alpha)> ChargeShopMaxDraw{}; // ChargeShopMaxDraw__Fiiii
    inline constexpr Function<0x1eaf40, void(int x, int y, int alpha)> ChargeShopBoardDraw{}; // ChargeShopBoardDraw__Fiii
    inline constexpr Function<0x1eb2d0, int(int item, int sold)> CalItemMoney{}; // CalItemMoney__Fii
    inline constexpr Function<0x1eb310, int(Address weaponHave, int sold)> WeaponCalMoney{}; // WeaponCalMoney__FP11WEAPON_HAVEi
    inline constexpr Function<0x1eb3a0, int()> BuyMoneyCheck2{}; // BuyMoneyCheck2__Fv
    inline constexpr Function<0x1eb540, int()> SellMoneyCheck2{}; // SellMoneyCheck2__Fv
    inline constexpr Function<0x1eb600, void()> IncludeBuyItem2{}; // IncludeBuyItem2__Fv
    inline constexpr Function<0x1eb7b0, int()> CheckBuyItemFunc2{}; // CheckBuyItemFunc2__Fv
    inline constexpr Function<0x1eb980, void()> ExitItemShop2{}; // ExitItemShop2__Fv
    inline constexpr Function<0x1eba20, void()> ShopSpecialFunc{}; // ShopSpecialFunc__Fv
    inline constexpr Function<0x1ebb50, int(int item, int item2)> CompItem1{}; // CompItem1__Fii
    inline constexpr Function<0x1ebc70, int(Address itemPack)> SeitonShopItemBoardSub{}; // SeitonShopItemBoardSub__FP9ITEM_PACK
    inline constexpr Function<0x1ebdb0, void(Address itemPack)> SeitonShopItemBoard{}; // SeitonShopItemBoard__FP9ITEM_PACK
    inline constexpr Function<0x1ebe40, int(Address attachList, Address attachList2)> CompAttach1{}; // CompAttach1__FP11ATTACH_LISTP11ATTACH_LIST
    inline constexpr Function<0x1ebf40, int(Address attachList)> SeitonShopAttachBoardSub{}; // SeitonShopAttachBoardSub__FP11ATTACH_LIST
    inline constexpr Function<0x1ec080, void(Address attachList)> SeitonShopAttachBoard{}; // SeitonShopAttachBoard__FP11ATTACH_LIST
    inline constexpr Function<0x1ec120, int()> ItemShopLoop2{}; // ItemShopLoop2__Fv
    inline constexpr Function<0x1ec170, void()> CheckSideKey2{}; // CheckSideKey2__Fv
    inline constexpr Function<0x1ec370, void(int x, int y, int alpha)> DrawItemShopBoard2{}; // DrawItemShopBoard2__Fiii
    inline constexpr Function<0x1ec640, void(int x, int y, int alpha)> DrawMoneyCheckBoard2{}; // DrawMoneyCheckBoard2__Fiii
    inline constexpr Function<0x1ec7d0, void(int x, int y, int alpha)> DrawCheckButton{}; // DrawCheckButton__Fiii
    inline constexpr Function<0x1ec870, void(int sold, int x, int y, int top, int bottom, int alpha)> DrawSmallSellTicket{}; // DrawSmallSellTicket__Fiiiiii
    inline constexpr Function<0x1ec950, void(int sold, int number, int x, int y, int alpha)> DrawBigSellTicket{}; // DrawBigSellTicket__Fiiiii
    inline constexpr Function<0x1eca30, void(int startX, int y, int top, int bottom, int alpha)> DrawSellTicket_2{}; // DrawSellTicket_2__Fiiiii
    inline constexpr Function<0x1ecbc0, void(int startX, int startY, int top, int bottom, int cursor, int item, int alpha)> DrawLocalTicket{}; // DrawLocalTicket__Fiiiiiii
    inline constexpr Function<0x1ecd10, void(int x, int y, int top, int bottom, int alpha)> DrawSellTicket22{}; // DrawSellTicket22__Fiiiii
    inline constexpr Function<0x1ecf90, void()> ShopCancelGoodReturn2{}; // ShopCancelGoodReturn2__Fv
    inline constexpr Function<0x1ed470, int(int townNo, int shopId)> GetNowMasterMsgNo2{}; // GetNowMasterMsgNo2__Fii
    inline constexpr Function<0x1ed6e0, void(int townNo)> ShopModelMsgFunc{}; // ShopModelMsgFunc__Fi
    inline constexpr Function<0x1ed9c0, void()> SetShopTalkMsgPos{}; // SetShopTalkMsgPos__Fv
    inline constexpr Function<0x1eda80, void(int townNo, int shopId, Address path)> ItemShopGetPacFileName{}; // ItemShopGetPacFileName__FiiPc
    inline constexpr Function<0x1edb60, void(int townNo, int shopId, Address packFile)> ItemShopGetImgFileName{}; // ItemShopGetImgFileName__FiiPc
    inline constexpr Function<0x1edbf0, void()> ItemShopMemoryAlloc{}; // ItemShopMemoryAlloc__Fv
    inline constexpr Function<0x1edd00, void()> ItemPosInfoInit{}; // ItemPosInfoInit__Fv
    inline constexpr Function<0x1edea0, void(int shopId)> ItemShopGoodInitialize{}; // ItemShopGoodInitialize__Fi
    inline constexpr Function<0x1ee0f0, void(Address params, int edMenuShop, int readBuffer)> InitItemShop2{}; // InitItemShop2__FPiii
    inline constexpr Function<0x1ee280, void()> ItemShopSelectKey2{}; // ItemShopSelectKey2__Fv
    inline constexpr Function<0x1eed70, int()> ItemShopKey2{}; // ItemShopKey2__Fv
    inline constexpr Function<0x1f0800, void()> ItemShopDraw2{}; // ItemShopDraw2__Fv
    inline constexpr Function<0x1f1250, Pointer<FishExchangeItem>(int listNo)> GetExchangeItemList{}; // GetExchangeItemList__Fi
    inline constexpr Function<0x1f1270, int()> GetMardanGareyanFlag{}; // GetMardanGareyanFlag__Fv
    inline constexpr Function<0x1f1290, void(int got)> SetAlreadyGetMardanWeapon{}; // SetAlreadyGetMardanWeapon__Fi
    inline constexpr Function<0x1f12c0, void(int points)> SetFishMardanGarayanNum{}; // SetFishMardanGarayanNum__Fi
    inline constexpr Function<0x1f1340, int()> GetFishMardanGarayanNum{}; // GetFishMardanGarayanNum__Fv
    inline constexpr Function<0x1f1370, void()> ClearFishMardanGarayanNum{}; // ClearFishMardanGarayanNum__Fv
    inline constexpr Function<0x1f13a0, int()> AlreadyGetMardanWeapon{}; // AlreadyGetMardanWeapon__Fv
    inline constexpr Function<0x1f1410, void(Address unused, Address params, int exchangeNo)> InitFishingExchange{}; // InitFishingExchange__FP1Pii
    inline constexpr Function<0x1f15d0, void()> FishMenuTextureLoad{}; // FishMenuTextureLoad__Fv
    inline constexpr Function<0x1f1880, int()> FishingExchangeKey{}; // FishingExchangeKey__Fv
    inline constexpr Function<0x1f2420, void(int x, int y, int w, int alpha)> FishImageIconDraw{}; // FishImageIconDraw__Fiiii
    inline constexpr Function<0x1f2480, void(int x, int y, int alpha)> FishExchangeItemDraw{}; // FishExchangeItemDraw__Fiii
    inline constexpr Function<0x1f2c10, void()> FishingExchangeDraw{}; // FishingExchangeDraw__Fv
    inline constexpr Function<0x1f2d30, void()> ExitFishingExchange{}; // ExitFishingExchange__Fv
    inline constexpr Function<0x1f2db0, int()> FishingExchangeLoop{}; // FishingExchangeLoop__Fv
    inline constexpr Function<0x1f2e10, int(int fish)> GetFishMsgNo{}; // GetFishMsgNo__Fi
    inline constexpr Function<0x1f2e50, Pointer<SaveFishRank>(int row)> GetFishingRankData{}; // GetFishingRankData__Fi
    inline constexpr Function<0x1f2e80, void(Address buffer, Address params, int argument)> InitFishRecordView{}; // InitFishRecordView__FP1Pii
    inline constexpr Function<0x1f2fa0, void()> ExitFishRecord{}; // ExitFishRecord__Fv
    inline constexpr Function<0x1f3000, void()> FishRecordTextureEnter{}; // FishRecordTextureEnter__Fv
    inline constexpr Function<0x1f31e0, int()> FishRecordViewKey{}; // FishRecordViewKey__Fv
    inline constexpr Function<0x1f35f0, void(int x, int y, int alpha)> FishRecordViewBoard{}; // FishRecordViewBoard__Fiii
    inline constexpr Function<0x1f3c40, void()> FishRecordViewDraw{}; // FishRecordViewDraw__Fv
    inline constexpr Function<0x1f3d60, int()> FishRecordViewLoop{}; // FishRecordViewLoop__Fv
    inline constexpr Function<0x1f3da0, int(int chara2)> GetDefaultWeaponNo{}; // GetDefaultWeaponNo__Fi
    inline constexpr Function<0x1f3dc0, int(int weaponId)> IsDefaultWeapon{}; // IsDefaultWeapon__Fi
    inline constexpr Function<0x1f3e50, void(int nowEquipKind, int nowEquipNumber)> SetNowEquipWeaponDataForMsg{}; // SetNowEquipWeaponDataForMsg__Fii
    inline constexpr Function<0x1f3e70, void(Address out, Address out2)> GetNowEquipWeaponDataForMsg{}; // GetNowEquipWeaponDataForMsg__FRiRi
    inline constexpr Function<0x1f3ee0, Pointer<SpriteRgba>(int colourSteps)> GetGradationColorInfo2{}; // GetGradationColorInfo2__Fi
    inline constexpr Function<0x1f3f00, Pointer<WeaponHave>()> GetNowSelectWeapon{}; // GetNowSelectWeapon__Fv
    inline constexpr Function<0x1f3f40, int()> EscapeDungeonMode{}; // EscapeDungeonMode__Fv
    inline constexpr Function<0x1f3fa0, void(int escapeDungeon)> SetEscapeDngFlag{}; // SetEscapeDngFlag__Fi
    inline constexpr Function<0x1f3fb0, int()> GetEscapeDngFlag{}; // GetEscapeDngFlag__Fv
    inline constexpr Function<0x1f3fc0, void(int interiorOut)> SetInteriorOutFlag{}; // SetInteriorOutFlag__Fi
    inline constexpr Function<0x1f3fd0, int()> GetInteriorOutFlag{}; // GetInteriorOutFlag__Fv
    inline constexpr Function<0x1f3fe0, void(int x, int y, int alpha)> DrawDngYesNoDialog{}; // DrawDngYesNoDialog__Fiii
    inline constexpr Function<0x1f40a0, int()> GetMenuModeMax{}; // GetMenuModeMax__Fv
    inline constexpr Function<0x1f4110, void(int battleMenuCursor, Address intVector)> GetMenuIconPos{}; // GetMenuIconPos__FiPi
    inline constexpr Function<0x1f4160, void(Address out, int menuMode)> BtlMenuMekeIconInfo{}; // BtlMenuMekeIconInfo__FPii
    inline constexpr Function<0x1f4250, void()> DrawBtlMenuBar{}; // DrawBtlMenuBar__Fv
    inline constexpr Function<0x1f44f0, int()> GetLimmitMsg{}; // GetLimmitMsg__Fv
    inline constexpr Function<0x1f4560, void()> DrawBattleMain{}; // DrawBattleMain__Fv
    inline constexpr Function<0x1f4870, void(int x, int line, int charaWeapon, int alpha)> DrawOtherCharaStatus{}; // DrawOtherCharaStatus__Fiiii
    inline constexpr Function<0x1f4d00, void(int r4, int y, int charaWeapon, int alpha)> DngComStatus{}; // DngComStatus__Fiiii
    inline constexpr Function<0x1f5420, void(Float x, Float y, int chara2, int alpha, int unused, int wait, int unused2, int unused3)> DrawSelCharaStatus{}; // DrawSelCharaStatus__Fffiiiiii
    inline constexpr Function<0x1f5810, void()> DrawBtlAtoraSelect{}; // DrawBtlAtoraSelect__Fv
    inline constexpr Function<0x1f5830, void()> BtlDrawOption{}; // BtlDrawOption__Fv
    inline constexpr Function<0x1f5860, void()> BtlDrawSave{}; // BtlDrawSave__Fv
    inline constexpr Function<0x1f58a0, void()> BtlMenuTexBlockEnter{}; // BtlMenuTexBlockEnter__Fv
    inline constexpr Function<0x1f59c0, void()> BattleMenuTexEnter{}; // BattleMenuTexEnter__Fv
    inline constexpr Function<0x1f5b00, void(int unused)> ExitBattleMenu{}; // ExitBattleMenu__Fi
    inline constexpr Function<0x1f5cf0, void(Address params, int mode)> BattleMenuInit{}; // BattleMenuInit__FPii
    inline constexpr Function<0x1f6150, int(int battleHelpOn)> BtlMenuDrawSpecialFlag{}; // BtlMenuDrawSpecialFlag__Fi
    inline constexpr Function<0x1f61e0, void()> BattleMenuDraw{}; // BattleMenuDraw__Fv
    inline constexpr Function<0x1f6720, int()> BattleMenuCursor{}; // BattleMenuCursor__Fv
    inline constexpr Function<0x1f68c0, void()> BattleMenuAppear{}; // BattleMenuAppear__Fv
    inline constexpr Function<0x1f6a40, int()> BattleMenuExit{}; // BattleMenuExit__Fv
    inline constexpr Function<0x1f6b20, int()> BattleMenuSelect{}; // BattleMenuSelect__Fv
    inline constexpr Function<0x1f6f60, int(int way)> ToFromSelect{}; // ToFromSelect__Fi
    inline constexpr Function<0x1f7200, void()> ForBackMenu{}; // ForBackMenu__Fv
    inline constexpr Function<0x1f72e0, void(Address dest)> InitMenuChara{}; // InitMenuChara__FP1
    inline constexpr Function<0x1f7440, int()> BattleMenuCharaKey{}; // BattleMenuCharaKey__Fv
    inline constexpr Function<0x1f7e30, void()> DrawCharaSelect{}; // DrawCharaSelect__Fv
    inline constexpr Function<0x1f8d30, void(Address rect, Address weapon, int alpha)> DrawWepDamageDraw{}; // DrawWepDamageDraw__F4RECTP11WEAPON_HAVEi
    inline constexpr Function<0x1f91f0, void(int x, int y, Address weapon, int statusKind, int alpha)> DrawWepStatus{}; // DrawWepStatus__FiiP11WEAPON_HAVEii
    inline constexpr Function<0x1f92d0, void(int x, int y, Address weaponHave, int alpha)> DrawWepVolumeDisplay{}; // DrawWepVolumeDisplay__FiiP11WEAPON_HAVEi
    inline constexpr Function<0x1f9580, void(int x, int topY, int unused, int alpha, int color)> DrawWeaponNameBoard{}; // DrawWeaponNameBoard__Fiiiii
    inline constexpr Function<0x1f96c0, int(int centerX, int mesWidth_system)> GetWeaponNamePutX{}; // GetWeaponNamePutX__Fii
    inline constexpr Function<0x1f96d0, void(int y, int onlySelected, int alpha)> WeaponNameDraw{}; // WeaponNameDraw__Fiii
    inline constexpr Function<0x1f9c20, void(Address screenRect, int width, Address volumes, int colourSteps, int alpha, int drawOthers, int others)> WepStatusVolumeDraw{}; // WepStatusVolumeDraw__F4RECTiPiiiii
    inline constexpr Function<0x1f9e40, void(int x, int y, int barBase, int colorNo)> DrawWeaponStatusWaku{}; // DrawWeaponStatusWaku__Fiiii
    inline constexpr Function<0x1f9eb0, void(int x, int y, int alpha)> DrawLimmitMax{}; // DrawLimmitMax__Fiii
    inline constexpr Function<0x1f9f10, void(int x, int topY, int offset, int alpha)> DrawBtlMenuLRCursor{}; // DrawBtlMenuLRCursor__Fiiii
    inline constexpr Function<0x1fa0b0, void(int r4, int r5, Address weaponHave, int tagMode, int item, int alpha)> DrawWeaponStatusTag{}; // DrawWeaponStatusTag__FiiP11WEAPON_HAVEiii
    inline constexpr Function<0x1fa870, void(int x, int y, Address weaponHave, int tagMode, int item, int r)> DrawWeaponElemTag{}; // DrawWeaponElemTag__FiiP11WEAPON_HAVEiii
    inline constexpr Function<0x1faca0, void(int x, int y, Address weaponHave, int tagMode, int item, int r9)> DrawWeaponVsMonster{}; // DrawWeaponVsMonster__FiiP11WEAPON_HAVEiii
    inline constexpr Function<0x1faff0, void(int x, int y, Address weaponHave, int tagMode, int buildUps, int r)> DrawWeaponTagBoard{}; // DrawWeaponTagBoard__FiiP11WEAPON_HAVEiii
    inline constexpr Function<0x1fb200, void(int x2, int y, Float x, Address character2, Address weaponHave, int statusKind, int holeScale, int alpha)> DrawAallWeapon{}; // DrawAallWeapon__FiifP10CCharacterP11WEAPON_HAVEiii
    inline constexpr Function<0x1fb760, void(int weaponSelectScroll, Float weaponSelectSpeed, int weaponSlot, int alpha)> BtlWeaponDraw{}; // BtlWeaponDraw__Fifii
    inline constexpr Function<0x1fbeb0, int(Address weaponHave)> NowWeaponStatusValue{}; // NowWeaponStatusValue__FP11WEAPON_HAVE
    inline constexpr Function<0x1fbfd0, int(int item)> EnableWeaponElemNone{}; // EnableWeaponElemNone__Fi
    inline constexpr Function<0x1fc050, void(Address weaponHave, Address weaponHave2)> WeaponMenuCheckElemValue{}; // WeaponMenuCheckElemValue__FP11WEAPON_HAVEP11WEAPON_HAVE
    inline constexpr Function<0x1fc110, int(Address weaponHave, Address weaponHave2, int element)> WeaponMenuCheckEnableSetElem{}; // WeaponMenuCheckEnableSetElem__FP11WEAPON_HAVEP11WEAPON_HAVEi
    inline constexpr Function<0x1fc220, void(int x, int y, int alpha)> DrawWeaponSelectDialog{}; // DrawWeaponSelectDialog__Fiii
    inline constexpr Function<0x1fc750, void(int openMode, int character2)> InitWeaponSelect{}; // InitWeaponSelect__Fii
    inline constexpr Function<0x1fcb20, void()> ExitWeaponMenuSelect{}; // ExitWeaponMenuSelect__Fv
    inline constexpr Function<0x1fcdf0, void()> WeaponMenuSelect{}; // WeaponMenuSelect__Fv
    inline constexpr Function<0x1fde70, int(int boardCursor, int nowWeaponStatusValue)> WeaponMenuKastumSelectUp{}; // WeaponMenuKastumSelectUp__Fii
    inline constexpr Function<0x1fded0, int(int select, int nowWeaponStatusValue)> WeaponMenuKastumSelectDown{}; // WeaponMenuKastumSelectDown__Fii
    inline constexpr Function<0x1fdf20, void()> WeaponSelectKey{}; // WeaponSelectKey__Fv
    inline constexpr Function<0x1ff6b0, void()> WepAttachHaveCancel{}; // WepAttachHaveCancel__Fv
    inline constexpr Function<0x1ff850, void()> WeaponMenuAttachModeKey{}; // WeaponMenuAttachModeKey__Fv
    inline constexpr Function<0x1ffa90, void()> WeaponMenuActWepKey{}; // WeaponMenuActWepKey__Fv
    inline constexpr Function<0x1ffb60, void()> WeaponMenuTagKey{}; // WeaponMenuTagKey__Fv
    inline constexpr Function<0x200120, void()> WeaponMenuAttachWepKey{}; // WeaponMenuAttachWepKey__Fv
    inline constexpr Function<0x200540, void()> WeaponMenuAttachKey{}; // WeaponMenuAttachKey__Fv
    inline constexpr Function<0x2007b0, void(int x, int y, int alpha)> RepairAndLevelUpDraw{}; // RepairAndLevelUpDraw__Fiii
    inline constexpr Function<0x200a40, void(int x, int y, int boardCursor)> DrawBuildUpWeaponSelect{}; // DrawBuildUpWeaponSelect__Fiii
    inline constexpr Function<0x200c80, void()> WeaponMenuDraw{}; // WeaponMenuDraw__Fv
    inline constexpr Function<0x201e30, int(Address unused, Address unused2, int boardCursor)> ItemTrushKey{}; // ItemTrushKey__FPiPii
    inline constexpr Function<0x202120, void()> DrawTrushItem{}; // DrawTrushItem__Fv
    inline constexpr Function<0x202420, void()> ExitItemSelect{}; // ExitItemSelect__Fv
    inline constexpr Function<0x2024b0, void(Address dest, Address out)> StartBGReadItemMenuWepIcon{}; // StartBGReadItemMenuWepIcon__FP1Ri
    inline constexpr Function<0x202510, void()> ReadSyncItemMenuWepIcon{}; // ReadSyncItemMenuWepIcon__Fv
    inline constexpr Function<0x2025e0, void(int unused, int chara2)> InitItemMode{}; // InitItemMode__Fii
    inline constexpr Function<0x202c10, void()> InitItemTrushStart{}; // InitItemTrushStart__Fv
    inline constexpr Function<0x202c90, void()> ExistItemMenu{}; // ExistItemMenu__Fv
    inline constexpr Function<0x202d50, void()> ChangeMenuChara{}; // ChangeMenuChara__Fv
    inline constexpr Function<0x202f10, void()> ItemMenuMainKey{}; // ItemMenuMainKey__Fv
    inline constexpr Function<0x2059b0, void()> ItemMenuModeDraw{}; // ItemMenuModeDraw__Fv
    inline constexpr Function<0x2063e0, void()> ItemMenuModeKey{}; // ItemMenuModeKey__Fv
    inline constexpr Function<0x2068c0, void(int x, int y, int alpha)> ActiveItemDraw{}; // ActiveItemDraw__Fiii
    inline constexpr Function<0x206ab0, void()> MenuCharaPolyDraw{}; // MenuCharaPolyDraw__Fv
    inline constexpr Function<0x206b40, void(int x, int y, int chara2, int alpha)> ItemMenuCharaStatusDraw{}; // ItemMenuCharaStatusDraw__Fiiii
    inline constexpr Function<0x2078e0, void(int item)> ItemNaviCursor{}; // ItemNaviCursor__Fi
    inline constexpr Function<0x207bc0, void(int x, int y, int chara2, int scaled, int alpha)> CharaStatusMsgDraw{}; // CharaStatusMsgDraw__Fiiiii
    inline constexpr Function<0x207df0, void()> BattleMenuAtoraKey{}; // BattleMenuAtoraKey__Fv
    inline constexpr Function<0x207ef0, void(int mode, int arg, Address buffer2)> InitMenuMove{}; // InitMenuMove__FiiP1
    inline constexpr Function<0x208310, void()> GetTownOrDngPos{}; // GetTownOrDngPos__Fv
    inline constexpr Function<0x208490, int()> MenuMoveKey{}; // MenuMoveKey__Fv
    inline constexpr Function<0x208ff0, void()> DrawMenuMove{}; // DrawMenuMove__Fv
    inline constexpr Function<0x209cc0, void(int x, int y, int alpha)> DrawEscapeItem{}; // DrawEscapeItem__Fiii
    inline constexpr Function<0x209f80, void(int loadedMap, Address dest)> StartLoadWorldMap{}; // StartLoadWorldMap__FiP1
    inline constexpr Function<0x20a040, int()> LoadWorldMap{}; // LoadWorldMap__Fv
    inline constexpr Function<0x20a370, void()> LocalDrawWorldMap{}; // LocalDrawWorldMap__Fv
    inline constexpr Function<0x20a3e0, void(int alpha)> DrawWorldMap{}; // DrawWorldMap__Fi
    inline constexpr Function<0x20a430, void(Address mapJumpCompare, Address mapJumpCompare2)> MenuDataSwap{}; // MenuDataSwap__FP16MAP_JUMP_COMPAREP16MAP_JUMP_COMPARE
    inline constexpr Function<0x20a4a0, int(int directions, Address nearWorldPos)> GetNearWorldPos{}; // GetNearWorldPos__FiPi
    inline constexpr Function<0x20a860, void()> WorldMapMoveKey{}; // WorldMapMoveKey__Fv
    inline constexpr Function<0x20a9b0, void(int unused)> DrawMapCheck{}; // DrawMapCheck__Fi
    inline constexpr Function<0x20ab00, int(int map, int flag)> GetVisitInfo{}; // GetVisitInfo__Fii
    inline constexpr Function<0x20ac70, int()> IsLoadMapNo{}; // IsLoadMapNo__Fv
    inline constexpr Function<0x20ad80, int(int mapNumber)> MapNoTransFunc{}; // MapNoTransFunc__Fi
    inline constexpr Function<0x20ae60, void()> BattleMenuOptionKey{}; // BattleMenuOptionKey__Fv
    inline constexpr Function<0x20af70, void()> BattleMenuSaveKey{}; // BattleMenuSaveKey__Fv
    inline constexpr Function<0x20b070, void(Address textures, Address buffer2)> BattleManualInit{}; // BattleManualInit__FPiP1
    inline constexpr Function<0x20b090, void()> BattleManualKey{}; // BattleManualKey__Fv
    inline constexpr Function<0x20b190, void()> BattleManualDraw{}; // BattleManualDraw__Fv
    inline constexpr Function<0x20b1b0, void(Address nowMax, int penX, int y, int color, int alpha)> DrawStatusNumberNowAndMax{}; // DrawStatusNumberNowAndMax__FPiiiii
    inline constexpr Function<0x20b2e0, void(int holeScales, int y, Address weaponHave, int holeScale, int alpha)> DrawWepHole{}; // DrawWepHole__FiiP11WEAPON_HAVEii
    inline constexpr Function<0x20b580, void(Address self)> MenuClsMes_InitMes{}; // InitMes__10MenuClsMesFv
    inline constexpr Function<0x20b5a0, void(Address self)> MenuClsMes_InitData{}; // InitData__10MenuClsMesFv
    inline constexpr Function<0x20b5d0, void(Address self, Address packFile)> MenuClsMes_SetBuffInfo{}; // SetBuffInfo__10MenuClsMesFPs
    inline constexpr Function<0x20b7f0, void(Address self, Address weapon)> MenuClsMes_NowWeaponStatus{}; // NowWeaponStatus__10MenuClsMesFP11WEAPON_HAVE
    inline constexpr Function<0x20b960, void(Address self)> MenuClsMes_Step{}; // Step__10MenuClsMesFv
    inline constexpr Function<0x20b9e0, void(Address self, int x, int y, int alpha)> MenuClsMes_Draw1{}; // Draw1__10MenuClsMesFiii
    inline constexpr Function<0x20bec0, int(int menuMode)> NowGetGameFlagForBtlMenu{}; // NowGetGameFlagForBtlMenu__Fi
    inline constexpr Function<0x20bf80, int()> GetMenuHebikiriFlag{}; // GetMenuHebikiriFlag__Fv
    inline constexpr Function<0x20bfb0, void(int charaWeapon)> EquipDefaultWeapon{}; // EquipDefaultWeapon__Fi
    inline constexpr Function<0x20c070, void(int x, int y, int width, int height, Address name, int still, int alpha)> DrawMenuNothing{}; // DrawMenuNothing__FiiiiPcii
    inline constexpr Function<0x20c3d0, int()> GetMenuItemUseVolume{}; // GetMenuItemUseVolume__Fv
    inline constexpr Function<0x20c3e0, int(Address status, int item, int chara2, int mode, Address weapon)> ItemUseFunc{}; // ItemUseFunc__FP11CUserStatusiiiP11WEAPON_HAVE
    inline constexpr Function<0x20cdd0, Float(Address weaponHave)> GetNowWeaponRate{}; // GetNowWeaponRate__FP11WEAPON_HAVE
    inline constexpr Function<0x20ce30, int(Address weaponHave)> WeaponStatusBreakEnable{}; // WeaponStatusBreakEnable__FP11WEAPON_HAVE
    inline constexpr Function<0x20ce70, int(Address weaponHave, Address buildUps)> WeaponStatusBuildUp{}; // WeaponStatusBuildUp__FP11WEAPON_HAVERi
    inline constexpr Function<0x20cf30, void(Address character2, Address weaponHave)> MenuWeaponSpSet{}; // MenuWeaponSpSet__FP10CCharacterP11WEAPON_HAVE
    inline constexpr Function<0x20d050, void(int menuCharaEffectRead)> SetMenuCharaEffectReadFlag{}; // SetMenuCharaEffectReadFlag__Fi
    inline constexpr Function<0x20d060, int()> GetMenuCharaEffectReadFlag{}; // GetMenuCharaEffectReadFlag__Fv
    inline constexpr Function<0x20d070, void()> GetDngWepEffectPointer{}; // GetDngWepEffectPointer__Fv
    inline constexpr Function<0x20d080, int()> GetWepEffectMenuReadBuf{}; // GetWepEffectMenuReadBuf__Fv
    inline constexpr Function<0x20d090, void(int oldEffectKind)> SetOldEffectKind{}; // SetOldEffectKind__Fi
    inline constexpr Function<0x20d0a0, void(Address wepEffectBuffer)> SetWepEffectMenuReadBuf{}; // SetWepEffectMenuReadBuf__FP1
    inline constexpr Function<0x20d0b0, void()> DngWepEffectReadStart{}; // DngWepEffectReadStart__Fv
    inline constexpr Function<0x20d170, void(int arg)> MenuWeaponEffectSet{}; // MenuWeaponEffectSet__Fi
    inline constexpr Function<0x20d1c0, int()> GetNowTestNo{}; // GetNowTestNo__Fv
    inline constexpr Function<0x20d1d0, int(Address buffer2, int chara2)> StartReadWepMDS{}; // StartReadWepMDS__FP1i
    inline constexpr Function<0x20d3b0, int(int kind)> GetMenuWeaponModelData{}; // GetMenuWeaponModelData__Fi
    inline constexpr Function<0x20d3d0, void()> InitMenuWeaponModelData{}; // InitMenuWeaponModelData__Fv
    inline constexpr Function<0x20d400, Pointer<MenuWeaponModelRef>(int weaponSlot)> GetMenuWeaponModelInfo{}; // GetMenuWeaponModelInfo__Fi
    inline constexpr Function<0x20d420, void()> InitMenuWeaponModelReference{}; // InitMenuWeaponModelReference__Fv
    inline constexpr Function<0x20d470, Pointer<MenuWeaponModelRef>(int weaponSlot, int model, int kind)> SetMenuWeaponModelReference{}; // SetMenuWeaponModelReference__Fiii
    inline constexpr Function<0x20d4a0, int(int modelNo)> GetMenuWeaponModelFrameNo{}; // GetMenuWeaponModelFrameNo__Fi
    inline constexpr Function<0x20d4c0, int(int chara2, int part, int weaponSlot)> EnterWeaponModel{}; // EnterWeaponModel__Fiii
    inline constexpr Function<0x20d930, void(int chara2, int block)> WeaponModelBuildFunc{}; // WeaponModelBuildFunc__Fii
    inline constexpr Function<0x20dd60, void(int weaponSlot, int menuWeaponModel, Address menuModelBuffer)> DngWeaponEquipModelBuild{}; // DngWeaponEquipModelBuild__FiiP1
    inline constexpr Function<0x20de80, int(int nowActiveCharaStatus)> GetNowMotionStepCnt{}; // GetNowMotionStepCnt__Fi
    inline constexpr Function<0x20dec0, int(int statusError)> GetNowActiveCharaStatus{}; // GetNowActiveCharaStatus__Fi
    inline constexpr Function<0x20def0, void(int chara2)> SetNowCharaMotionNo{}; // SetNowCharaMotionNo__Fi
    inline constexpr Function<0x20e020, void(int chara2)> SetItemMenuColor{}; // SetItemMenuColor__Fi
    inline constexpr Function<0x20e170, void()> SetItemMenuOldAmbient{}; // SetItemMenuOldAmbient__Fv
    inline constexpr Function<0x20e1a0, int(Address buffer2, int chara2, int slot)> StartLoadCharaMDS{}; // StartLoadCharaMDS__FP1ii
    inline constexpr Function<0x20e280, void(int chara2, int motion2)> MenuCharaMDSBuild2{}; // MenuCharaMDSBuild2__Fii
    inline constexpr Function<0x20e530, void(Address path, int charaNo)> GetCharaChangeReadCharaFilePath{}; // GetCharaChangeReadCharaFilePath__FPci
    inline constexpr Function<0x20e5b0, void(Address buffer, int chara)> CharaChangeInitToGL{}; // CharaChangeInitToGL__FP1i
    inline constexpr Function<0x20e8b0, void(int load)> CharaChangeInitToGL2{}; // CharaChangeInitToGL2__Fi
    inline constexpr Function<0x20e960, void()> BtMenuLoadChara{}; // BtMenuLoadChara__Fv
    inline constexpr Function<0x20ea00, void(int reload)> BtMenuLoad2{}; // BtMenuLoad2__Fi
    inline constexpr Function<0x20eae0, int()> EastKingCheckComplete{}; // EastKingCheckComplete__Fv
    inline constexpr Function<0x20eb60, void(int on)> SetMonsterNameDrawFlag{}; // SetMonsterNameDrawFlag__Fi
    inline constexpr Function<0x20eb70, int()> GetMonsterNameDrawFlag{}; // GetMonsterNameDrawFlag__Fv
    inline constexpr Function<0x20eb80, void(Address mes, Address text, Address colours)> MonsterNameInit{}; // MonsterNameInit__FP6ClsMesPsPUc
    inline constexpr Function<0x20ed90, void(int monster)> MonsterNameMake{}; // MonsterNameMake__Fi
    inline constexpr Function<0x20ee10, void(int x, int y)> MonsterNamePosSet{}; // MonsterNamePosSet__Fii
    inline constexpr Function<0x20ee70, void()> MonsterNameDraw{}; // MonsterNameDraw__Fv
    inline constexpr Function<0x20ef90, void(Address name, Address question, int message)> DngEscapeMsgInit{}; // DngEscapeMsgInit__FP6ClsMesP6ClsMesi
    inline constexpr Function<0x20f240, void()> DngEscapeMsgDraw{}; // DngEscapeMsgDraw__Fv
    inline constexpr Function<0x20f360, int()> DngEscapeMsgLoop{}; // DngEscapeMsgLoop__Fv
    inline constexpr Function<0x20f4d0, int(Address out, Address out2)> CheckItemThrow{}; // CheckItemThrow__FPiPi
    inline constexpr Function<0x20f680, void(Address weaponHave)> SetWeaponElementStatus{}; // SetWeaponElementStatus__FP11WEAPON_HAVE
    inline constexpr Function<0x20f6e0, int(int statusFlags)> CheckWeaponOptionStatus{}; // CheckWeaponOptionStatus__Fi
    inline constexpr Function<0x20f770, int(int optionNo)> IsWeaponOptionGoodOrBad{}; // IsWeaponOptionGoodOrBad__Fi
    inline constexpr Function<0x20f7b0, int(int item)> DefaultWeaponOptionSet{}; // DefaultWeaponOptionSet__Fi
    inline constexpr Function<0x20f7f0, void(Address weaponHave, int startX, int y, int alpha)> WeaponOptionStatusDraw{}; // WeaponOptionStatusDraw__FP11WEAPON_HAVEiii
    inline constexpr Function<0x20fa20, void(int x, int y, Address weaponHave, int alpha)> WeaponStarDraw{}; // WeaponStarDraw__FiiP11WEAPON_HAVEi
    inline constexpr Function<0x20fbe0, void(Address text, int chance, int low, int range)> LocalWeaponDataChange{}; // LocalWeaponDataChange__FPciii
    inline constexpr Function<0x20fce0, void(Address weaponHave, int gateKind)> WeaponDataChangeByRGate{}; // WeaponDataChangeByRGate__FP11WEAPON_HAVEi
    inline constexpr Function<0x2101d0, int(int item)> GetNumHowManyItemsHave{}; // GetNumHowManyItemsHave__Fi
    inline constexpr Function<0x2102e0, int()> GetEditMenuMax{}; // GetEditMenuMax__Fv
    inline constexpr Function<0x210320, void(int place)> DrawMenuIcon{}; // DrawMenuIcon__Fi
    inline constexpr Function<0x2103f0, void(int place, Address intVector)> GetEditMenuIconPos{}; // GetEditMenuIconPos__FiPi
    inline constexpr Function<0x2104f0, void()> DrawMoveMenuIcon{}; // DrawMoveMenuIcon__Fv
    inline constexpr Function<0x2106b0, int()> CalMoveFromMenuIcon{}; // CalMoveFromMenuIcon__Fv
    inline constexpr Function<0x2108f0, int()> CalMoveToMenuIcon{}; // CalMoveToMenuIcon__Fv
    inline constexpr Function<0x210ab0, void(Address rect, int atla)> EditMenuInit{}; // EditMenuInit__FPii
    inline constexpr Function<0x210da0, void()> EditMenuExit{}; // EditMenuExit__Fv
    inline constexpr Function<0x210e30, int(int shown)> GetDrawHelpWindow{}; // GetDrawHelpWindow__Fi
    inline constexpr Function<0x210ea0, int()> EditMenuLoop{}; // EditMenuLoop__Fv
    inline constexpr Function<0x210fb0, void()> EditMenuDraw{}; // EditMenuDraw__Fv
    inline constexpr Function<0x2112c0, int()> EditMenuStart{}; // EditMenuStart__Fv
    inline constexpr Function<0x211780, void()> EditMenuSelectDraw{}; // EditMenuSelectDraw__Fv
    inline constexpr Function<0x2119b0, int()> EditMenuSelect{}; // EditMenuSelect__Fv
    inline constexpr Function<0x211d40, void()> EditMenuToExitDraw{}; // EditMenuToExitDraw__Fv
    inline constexpr Function<0x211d60, int()> EditMenuToExit{}; // EditMenuToExit__Fv
    inline constexpr Function<0x211eb0, void()> AtoraSelectDraw{}; // AtoraSelectDraw__Fv
    inline constexpr Function<0x211f40, int()> AtoraSelect{}; // AtoraSelect__Fv
    inline constexpr Function<0x2120d0, void()> AtoraMoveDraw{}; // AtoraMoveDraw__Fv
    inline constexpr Function<0x2120e0, int()> AtoraMove{}; // AtoraMove__Fv
    inline constexpr Function<0x212110, void(int a, int alpha)> AnalyzeBackDraw{}; // AnalyzeBackDraw__Fii
    inline constexpr Function<0x212270, Float()> AnalyzeRequestPer{}; // AnalyzeRequestPer__Fv
    inline constexpr Function<0x212320, int()> AnalyzeBarDraw{}; // AnalyzeBarDraw__Fv
    inline constexpr Function<0x2129c0, void()> ToAnalyzeEditDraw{}; // ToAnalyzeEditDraw__Fv
    inline constexpr Function<0x212d10, void()> ToAnalyzeEdit{}; // ToAnalyzeEdit__Fv
    inline constexpr Function<0x212d60, void()> AnalyzeEditDraw{}; // AnalyzeEditDraw__Fv
    inline constexpr Function<0x212f20, int()> AnalyzeEdit{}; // AnalyzeEdit__Fv
    inline constexpr Function<0x212f80, void()> FromAnalyzeEditDraw{}; // FromAnalyzeEditDraw__Fv
    inline constexpr Function<0x212fd0, void()> FromAnalyzeEdit{}; // FromAnalyzeEdit__Fv
    inline constexpr Function<0x213080, void()> EditSaveDraw{}; // EditSaveDraw__Fv
    inline constexpr Function<0x213100, void()> EditSaveKey{}; // EditSaveKey__Fv
    inline constexpr Function<0x2131e0, void()> OptionDraw{}; // OptionDraw__Fv
    inline constexpr Function<0x213250, void()> EdOptionSelect{}; // EdOptionSelect__Fv
    inline constexpr Function<0x213350, int()> EdMenuManualKey{}; // EdMenuManualKey__Fv
    inline constexpr Function<0x213450, void()> EdMenuManualDraw{}; // EdMenuManualDraw__Fv
    inline constexpr Function<0x2134c0, void()> InitSaveFileInfoTbl{}; // InitSaveFileInfoTbl__Fv
    inline constexpr Function<0x213540, int(Address openAttribute)> GetOpenAttribute{}; // GetOpenAttribute__FPc
    inline constexpr Function<0x2135d0, void(Address self)> CMemoryCardAccess_Initialize{}; // Initialize__17CMemoryCardAccessFv
    inline constexpr Function<0x213750, int(Address self)> CMemoryCardAccess_InitForMC{}; // InitForMC__17CMemoryCardAccessFv
    inline constexpr Function<0x213850, void(Address self, Address size)> CMemoryCardAccess_SetBuff{}; // SetBuff__17CMemoryCardAccessFPc
    inline constexpr Function<0x213990, int(Address self, Address iconFiles)> CMemoryCardAccess_SetIconData{}; // SetIconData__17CMemoryCardAccessFP12MC_ICON_DATA
    inline constexpr Function<0x213a00, int(Address self)> CMemoryCardAccess_MakeMcIconSysInfo{}; // MakeMcIconSysInfo__17CMemoryCardAccessFv
    inline constexpr Function<0x213b90, int(Address self, int funcNo)> CMemoryCardAccess_SetFuncNo{}; // SetFuncNo__17CMemoryCardAccessFi
    inline constexpr Function<0x213be0, int(Address self)> CMemoryCardAccess_GetFuncNo{}; // GetFuncNo__17CMemoryCardAccessFv
    inline constexpr Function<0x213bf0, int(Address self)> CMemoryCardAccess_Step{}; // Step__17CMemoryCardAccessFv
    inline constexpr Function<0x213db0, void(Address self, Address versionText)> CMemoryCardAccess_SetVersion{}; // SetVersion__17CMemoryCardAccessFPc
    inline constexpr Function<0x213de0, int(Address self)> CMemoryCardAccess_GetVersion{}; // GetVersion__17CMemoryCardAccessFv
    inline constexpr Function<0x213df0, int(Address self)> CMemoryCardAccess_SearchMcType{}; // SearchMcType__17CMemoryCardAccessFv
    inline constexpr Function<0x214090, int(Address self)> CMemoryCardAccess_GetDir{}; // GetDir__17CMemoryCardAccessFv
    inline constexpr Function<0x214330, int(Address self)> CMemoryCardAccess_LoadSysConfig{}; // LoadSysConfig__17CMemoryCardAccessFv
    inline constexpr Function<0x2145d0, int(Address self)> CMemoryCardAccess_SaveSysConfig{}; // SaveSysConfig__17CMemoryCardAccessFv
    inline constexpr Function<0x2148e0, int(Address self)> CMemoryCardAccess_Write{}; // Write__17CMemoryCardAccessFv
    inline constexpr Function<0x2149e0, int(Address self)> CMemoryCardAccess_Convert{}; // Convert__17CMemoryCardAccessFv
    inline constexpr Function<0x214d20, int(Address self)> CMemoryCardAccess_MakeDir{}; // MakeDir__17CMemoryCardAccessFv
    inline constexpr Function<0x2154a0, int(Address self, int errorFileNo)> CMemoryCardAccess_GetSaveFileInfoFromMc{}; // GetSaveFileInfoFromMc__17CMemoryCardAccessFi
    inline constexpr Function<0x215a30, int(Address self)> CMemoryCardAccess_GetAllSaveFileInfo{}; // GetAllSaveFileInfo__17CMemoryCardAccessFv
    inline constexpr Function<0x215b10, int(Address self, int slot)> CMemoryCardAccess_CheckFileNo{}; // CheckFileNo__17CMemoryCardAccessFi
    inline constexpr Function<0x215b90, int(Address self, int lastSave0)> CMemoryCardAccess_SaveToMc{}; // SaveToMc__17CMemoryCardAccessFi
    inline constexpr Function<0x216240, int(Address self, int cardSlot)> CMemoryCardAccess_LoadFromMc{}; // LoadFromMc__17CMemoryCardAccessFi
    inline constexpr Function<0x216650, int(Address self)> CMemoryCardAccess_FormatForMc{}; // FormatForMc__17CMemoryCardAccessFv
    inline constexpr Function<0x216820, int(Address self, int fileNo)> CMemoryCardAccess_DeleteFile{}; // DeleteFile__17CMemoryCardAccessFi
    inline constexpr Function<0x216980, int(Address self, int result)> CMemoryCardAccess_GetMsgNo{}; // GetMsgNo__17CMemoryCardAccessFi
    inline constexpr Function<0x216a50, void(Address self, int mcType)> CMemoryCardAccess_McError{}; // McError__17CMemoryCardAccessFi
    inline constexpr Function<0x216bf0, void(Address self)> CMemoryCardAccess_DmySync{}; // DmySync__17CMemoryCardAccessFv
    inline constexpr Function<0x216c40, int(Address self)> CMemoryCardAccess_McUnFormatForDebug{}; // McUnFormatForDebug__17CMemoryCardAccessFv
    inline constexpr Function<0x216d50, int(Address mcCardInfo)> McCheckMCPs2{}; // McCheckMCPs2__FP12MC_CARD_INFO
    inline constexpr Function<0x216d90, void(int x, int y, Address texture, Address intRect, int shade, int alpha)> DrawObjectVibe{}; // DrawObjectVibe__FiiP8CTexture8CRect<i>Uci
    inline constexpr Function<0x216ed0, void(int x, int y, Address texture, Address screenRect, int color, int alpha)> DrawObjectVibe2{}; // DrawObjectVibe__FiiP8CTexture4RECTUci
    inline constexpr Function<0x216f40, void(int x, int y, int vibrate, int x2)> DrawMenuObjectVibe{}; // DrawMenuObjectVibe__Fiiii
    inline constexpr Function<0x217010, void(Address texture, int windowKind, int x, int y, Float columns, Float rows, int alpha)> DrawMenuHelpWindow{}; // DrawMenuHelpWindow__FP8CTextureiiiffi
    inline constexpr Function<0x2173a0, void(int x, int y, Float helpW, Float helpH, int alpha, int x2, int y2, Address texture)> MenuHelpWinDraw2{}; // MenuHelpWinDraw__FiiffiiiP8CTexture
    inline constexpr Function<0x217710, void(int x, int y, Float width, Float height, int alpha, int x2, int y2, Address texture)> MenuHelpWinDraw23{}; // MenuHelpWinDraw2__FiiffiiiP8CTexture
    inline constexpr Function<0x217a60, void(int x, int y, Float helpW, Float helpH, int alpha)> MenuHelpWinDraw{}; // MenuHelpWinDraw__Fiiffi
    inline constexpr Function<0x217b00, void(Float x, Float y, int w, int h, int kind, Address texture, int alpha)> DrawMenuWaku{}; // DrawMenuWaku__FffiiiP8CTexturei
    inline constexpr Function<0x217dc0, int(int btGetFloorLevel, int dungeon, int y, Address texture, Address screenRect, int color, int stepFrames)> DrawMenuNumber{}; // DrawMenuNumber__FiiiP8CTexture4RECTii
    inline constexpr Function<0x217e20, void(int number, int x, int y, Address screenRect, Address texture, int right, int shade, int cellValue, int blue, int alpha)> DrawMenuNumber3{}; // DrawMenuNumber__Fiii4RECTP8CTextureiUcUcUci
    inline constexpr Function<0x217fd0, int(int btGetFloorLevel, int dungeon, int y, Address screenRect, Address texture, int right, int top, int bottom, int alpha)> DrawMenuNumber2{}; // DrawMenuNumber__Fiii4RECTP8CTextureiiii
    inline constexpr Function<0x218170, int(Address clsMes, int atraMsgNo)> GetMsgLengthMenu{}; // GetMsgLengthMenu__FP6ClsMesi
    inline constexpr Function<0x2181e0, Pointer<CTexture>(int chip, Address u, Address v)> RetCTexAtora{}; // RetCTexAtora__FiRiRi
    inline constexpr Function<0x2182c0, void(int x, int r5, int chip, int top, int bottom, int scale)> DrawAtoraParts{}; // DrawAtoraParts__Fiiiiii
    inline constexpr Function<0x218470, int(int atla)> SearchAtoraInfo{}; // SearchAtoraInfo__Fi
    inline constexpr Function<0x218500, int(int atla)> AtoraAllTipGet{}; // AtoraAllTipGet__Fi
    inline constexpr Function<0x2185a0, int(int village, int chipNo)> AlreadyPeopleTalk{}; // AlreadyPeopleTalk__Fii
    inline constexpr Function<0x218610, int(Address editPartsInfo2)> AtoraCompOrEvent{}; // AtoraCompOrEvent__FP14EDITPARTS_INFO
    inline constexpr Function<0x218780, int(int village)> AtraBoardMaxNum{}; // AtraBoardMaxNum__Fi
    inline constexpr Function<0x218810, int(Address editPartsInfo2, int piece)> AtoraTipStatusSearch{}; // AtoraTipStatusSearch__FP14EDITPARTS_INFOi
    inline constexpr Function<0x2188e0, int(Address editChipAttachment)> AtraTipCanDisplay{}; // AtraTipCanDisplay__FP21EDIT_CHIP_ATTACH_DATA
    inline constexpr Function<0x218960, void(int x, int y, Address info, int piece, int count2, int alpha)> AtoraTipRelationDraw{}; // AtoraTipRelationDraw__FiiP14EDITPARTS_INFOiii
    inline constexpr Function<0x218b60, void(int atla, Address out)> AtoraBoardEnableMovePos{}; // AtoraBoardEnableMovePos__FiPi
    inline constexpr Function<0x218c70, int(Address movable, int fromPos, int firstPos)> AtoraBoardGoToPos{}; // AtoraBoardGoToPos__FPiii
    inline constexpr Function<0x218cc0, int(int mapNo, int atraNo)> GetAtraMsgNo{}; // GetAtraMsgNo__Fii
    inline constexpr Function<0x218da0, int(int village, int atla, int row)> AtoraMsgNoGet{}; // AtoraMsgNoGet__Fiii
    inline constexpr Function<0x218fa0, int(int village, int chip)> AtoraTipOnlyMsgNoGet{}; // AtoraTipOnlyMsgNoGet__Fii
    inline constexpr Function<0x219000, void(int chip, Address out, Address out2)> AtoraTipGetTexPos{}; // AtoraTipGetTexPos__FiRiRi
    inline constexpr Function<0x2190e0, void(int x, int y, int chip, int atoraAllTipGet, int alpha)> AtoraTipObjectOrPerson{}; // AtoraTipObjectOrPerson__Fiiiii
    inline constexpr Function<0x2191c0, Pointer<CTexture>(int gold, Address rgb)> AtoraTipHoleTexInfoGet{}; // AtoraTipHoleTexInfoGet__FiPUc
    inline constexpr Function<0x219210, void(Address info, int x, int y, int alpha)> AtoraPlateDrawHaichiBar{}; // AtoraPlateDrawHaichiBar__FP14EDITPARTS_INFOiii
    inline constexpr Function<0x2192f0, void(Address editPartsInfo2, int x, int y, int alpha)> DrawAtraBuildNum{}; // DrawAtraBuildNum__FP14EDITPARTS_INFOiii
    inline constexpr Function<0x219460, void(int x, int y, int part, int alpha)> DrawAtora{}; // DrawAtora__Fiiii
    inline constexpr Function<0x219cc0, void(int x, int y, int alpha)> DrawAtoraNothing{}; // DrawAtoraNothing__Fiii
    inline constexpr Function<0x219fc0, void(Address clsMes, int x, int y)> DrawMsgAtraWarning{}; // DrawMsgAtraWarning__FP6ClsMesii
    inline constexpr Function<0x21a060, void()> AtoraTipInfoInit{}; // AtoraTipInfoInit__Fv
    inline constexpr Function<0x21a090, int()> GetMenuAtraEventFlag{}; // GetMenuAtraEventFlag__Fv
    inline constexpr Function<0x21a0a0, void(int eventFlag)> SetMenuAtraEventFlag{}; // SetMenuAtraEventFlag__Fi
    inline constexpr Function<0x21a0b0, void()> MenuAtoraAfterFadeIn{}; // MenuAtoraAfterFadeIn__Fv
    inline constexpr Function<0x21a130, void(int mode, int town, Address blocks, Address buffer2)> InitMenuAtora1{}; // InitMenuAtora1__FiiPiP1
    inline constexpr Function<0x21a440, void(int village)> InitMenuAtoraSelect{}; // InitMenuAtoraSelect__Fi
    inline constexpr Function<0x21a890, void()> ExitAtoraSelect{}; // ExitAtoraSelect__Fv
    inline constexpr Function<0x21a960, void()> AtoraTexInfoGet{}; // AtoraTexInfoGet__Fv
    inline constexpr Function<0x21aa80, void()> DrawMenuAtoraSelect{}; // DrawMenuAtoraSelect__Fv
    inline constexpr Function<0x21ae80, void(int page)> DrawAtoraSelect{}; // DrawAtoraSelect__Fi
    inline constexpr Function<0x21be70, int()> AtoraTextureEnter{}; // AtoraTextureEnter__Fv
    inline constexpr Function<0x21c020, int(int tipNo)> GetTipKind{}; // GetTipKind__Fi
    inline constexpr Function<0x21c090, int(int tipA, int tipB)> CompTip{}; // CompTip__Fii
    inline constexpr Function<0x21c160, int()> SeitonAtoraTipBoardSub{}; // SeitonAtoraTipBoardSub__Fv
    inline constexpr Function<0x21c270, void()> SeitonAtoraTipBoard{}; // SeitonAtoraTipBoard__Fv
    inline constexpr Function<0x21c2e0, int()> MenuAtoraSelectKey{}; // MenuAtoraSelectKey__Fv
    inline constexpr Function<0x21ca90, int()> AtoraBoardKey{}; // AtoraBoardKey__Fv
    inline constexpr Function<0x21d4c0, int()> AtoraTipKey{}; // AtoraTipKey__Fv
    inline constexpr Function<0x21d7c0, void()> AtoraMenuTipCancel{}; // AtoraMenuTipCancel__Fv
    inline constexpr Function<0x21d890, void()> AtoraBoardFadeEffect{}; // AtoraBoardFadeEffect__Fv
    inline constexpr Function<0x21dc60, void(int unused)> AtoraNameDraw{}; // AtoraNameDraw__Fi
    inline constexpr Function<0x21e020, void(int x, int y, int helpX, int helpY, int alpha)> OptionMenuDraw{}; // OptionMenuDraw__Fiiiii
    inline constexpr Function<0x21e450, void(int which, int alpha)> DrawOptionLRCur{}; // DrawOptionLRCur__Fii
    inline constexpr Function<0x21e4d0, void(int helpOff, int textureBlock, Address editMenuBuffer)> InitMenuOption{}; // InitMenuOption__FiiP1
    inline constexpr Function<0x21e780, void()> ExitMenuOption{}; // ExitMenuOption__Fv
    inline constexpr Function<0x21e910, void()> InitOptionFlag{}; // InitOptionFlag__Fv
    inline constexpr Function<0x21e960, void()> PrevOptionSetFunc{}; // PrevOptionSetFunc__Fv
    inline constexpr Function<0x21e9b0, int()> MenuOptionKey{}; // MenuOptionKey__Fv
    inline constexpr Function<0x21f2b0, void()> DrawMenuOption{}; // DrawMenuOption__Fv
    inline constexpr Function<0x21fae0, int()> OptionMenuFadeOutStart{}; // OptionMenuFadeOutStart__Fv
    inline constexpr Function<0x21fb10, void(int mode, int textureId, Address buffer)> InitMenuSave{}; // InitMenuSave__FiiP1
    inline constexpr Function<0x21fd80, void()> ExitSaveSelect{}; // ExitSaveSelect__Fv
    inline constexpr Function<0x21fed0, int()> MenuSaveKey{}; // MenuSaveKey__Fv
    inline constexpr Function<0x2203d0, void(Address unused2)> DrawMenuSave{}; // DrawMenuSave__FPc
    inline constexpr Function<0x220d90, int()> SaveMenuKeyFadeIn{}; // SaveMenuKeyFadeIn__Fv
    inline constexpr Function<0x220dd0, int()> SaveMenuKeyFadeOut{}; // SaveMenuKeyFadeOut__Fv
    inline constexpr Function<0x220e40, int()> SaveMenuKeyModeSelect{}; // SaveMenuKeyModeSelect__Fv
    inline constexpr Function<0x220f70, int()> SaveMenuKeyMcSelect{}; // SaveMenuKeyMcSelect__Fv
    inline constexpr Function<0x2211a0, int()> SaveMenuKeyCheckMcType{}; // SaveMenuKeyCheckMcType__Fv
    inline constexpr Function<0x221260, int()> SaveMenuKeyCheckMc{}; // SaveMenuKeyCheckMc__Fv
    inline constexpr Function<0x2214b0, int()> SaveMenuKeyLoadConfig{}; // SaveMenuKeyLoadConfig__Fv
    inline constexpr Function<0x221530, int()> SaveMenuKeyFileSelect{}; // SaveMenuKeyFileSelect__Fv
    inline constexpr Function<0x221730, int()> SaveMenuKeySaveCheck{}; // SaveMenuKeySaveCheck__Fv
    inline constexpr Function<0x2218a0, int()> SaveMenuKeySaveDecide{}; // SaveMenuKeySaveDecide__Fv
    inline constexpr Function<0x221980, int()> SaveMenuKeySave{}; // SaveMenuKeySave__Fv
    inline constexpr Function<0x221ab0, int()> SaveMenuKeyEndSave{}; // SaveMenuKeyEndSave__Fv
    inline constexpr Function<0x221b30, int()> SaveMenuKeyLoadDecide{}; // SaveMenuKeyLoadDecide__Fv
    inline constexpr Function<0x221c30, int()> SaveMenuKeyLoad{}; // SaveMenuKeyLoad__Fv
    inline constexpr Function<0x221d10, int()> SaveMenuKeyArart{}; // SaveMenuKeyArart__Fv
    inline constexpr Function<0x221e40, int()> SaveMenuKeyNewDirSelect{}; // SaveMenuKeyNewDirSelect__Fv
    inline constexpr Function<0x221f10, int()> SaveMenuKeyNewDir{}; // SaveMenuKeyNewDir__Fv
    inline constexpr Function<0x222020, int()> SaveMenuKeyFormat{}; // SaveMenuKeyFormat__Fv
    inline constexpr Function<0x222170, int()> SaveMenuKeyUnFormat{}; // SaveMenuKeyUnFormat__Fv
    inline constexpr Function<0x2221f0, int()> SaveMenuKeyDifVersion{}; // SaveMenuKeyDifVersion__Fv
    inline constexpr Function<0x222250, int()> SaveMenuKeyDelete{}; // SaveMenuKeyDelete__Fv
    inline constexpr Function<0x222260, int()> SaveMenuKeyCopy{}; // SaveMenuKeyCopy__Fv
    inline constexpr Function<0x222270, int()> SaveMenuKeyAfterEnding{}; // SaveMenuKeyAfterEnding__Fv
    inline constexpr Function<0x2222f0, int()> SaveMenuKeySaveDecideEnding{}; // SaveMenuKeySaveDecideEnding__Fv
    inline constexpr Function<0x222370, int()> SaveMenuKeySaveEnding{}; // SaveMenuKeySaveEnding__Fv
    inline constexpr Function<0x2223b0, int()> SaveMenuKeyEndSaveEnding{}; // SaveMenuKeyEndSaveEnding__Fv
    inline constexpr Function<0x222410, int()> GetSaveMenuMsgNo{}; // GetSaveMenuMsgNo__Fv
    inline constexpr Function<0x222640, int()> SaveMenuTextureEnter{}; // SaveMenuTextureEnter__Fv
    inline constexpr Function<0x222910, int()> SaveMenuEffectFadeOut{}; // SaveMenuEffectFadeOut__Fv
    inline constexpr Function<0x222940, void(int y, int height, Address out, Address out2, int alpha)> GetSaveBoardAlphaInfo{}; // GetSaveBoardAlphaInfo__FiiRiRii
    inline constexpr Function<0x222aa0, void(Address info, Address textures, int x, int y, int unused, int alpha)> DrawSaveBoard{}; // DrawSaveBoard__FP13SAVEDATA_INFOPP8CTextureiiii
    inline constexpr Function<0x223460, void(int x, int y, int alpha)> DrawNewFileTemplete{}; // DrawNewFileTemplete__Fiii
    inline constexpr Function<0x223940, int()> InitExistData{}; // InitExistData__Fv
    inline constexpr Function<0x223ac0, int()> SaveEnableCheck{}; // SaveEnableCheck__Fv
    inline constexpr Function<0x223c60, void(int block, Address wanted, Address pack, int x, int y, int vanish, int kind)> InitEventItemSelect{}; // InitEventItemSelect__FiPiP9ITEM_PACKiiii
    inline constexpr Function<0x2240e0, void()> EventItemSelectExit{}; // EventItemSelectExit__Fv
    inline constexpr Function<0x224140, int(Address chosen)> EventItemSelectLoop{}; // EventItemSelectLoop__FPi
    inline constexpr Function<0x224260, int(Address chosen)> EventItemSelectKey{}; // EventItemSelectKey__FPi
    inline constexpr Function<0x224910, void(Address texture, Address intRect, int x, int w, int kind, int alpha)> DrawEventAndFishMenuBoard_Ver{}; // DrawEventAndFishMenuBoard_Ver__FP8CTexture8CRect<i>iiii
    inline constexpr Function<0x224a60, void(Address tex, int x, int y, int alpha, int kind)> DrawEventAndFishMenuBoard{}; // DrawEventAndFishMenuBoard__FP8CTextureiiii
    inline constexpr Function<0x224d50, void()> EventItemSelectDraw{}; // EventItemSelectDraw__Fv
    inline constexpr Function<0x225420, void(int x, int y, int top, int bottom, int alpha, Address texture)> DrawEventItemBoard{}; // DrawEventItemBoard__FiiiiiP8CTexture
    inline constexpr Function<0x225530, int(int itemId)> PlayerAllItemCheck{}; // PlayerAllItemCheck__Fi
    inline constexpr Function<0x2255d0, int(int item)> GetAddAttachItem{}; // GetAddAttachItem__Fi
    inline constexpr Function<0x225600, int(int item)> TransWepNo{}; // TransWepNo__Fi
    inline constexpr Function<0x2256e0, int(int weaponId)> TransWepNoNewToOld{}; // TransWepNoNewToOld__Fi
    inline constexpr Function<0x225810, void(Address attachList, Address attachList2, Float rate)> PlusAttachmentVolume{}; // PlusAttachmentVolume__FP11ATTACH_LISTP11ATTACH_LISTf
    inline constexpr Function<0x225970, int(Address weaponHave, int attachNo)> GetWeaponAttachStatusUp{}; // GetWeaponAttachStatusUp__FP11WEAPON_HAVEi
    inline constexpr Function<0x225aa0, void(Address weaponHave)> SetWeaponAttachStatus{}; // SetWeaponAttachStatus__FP11WEAPON_HAVE
    inline constexpr Function<0x225b60, void(Address weaponHave, Address weaponHave2, int withAttach)> WeaponAllValueSet{}; // WeaponAllValueSet__FP11WEAPON_HAVEP11WEAPON_HAVEi
    inline constexpr Function<0x225f50, void(int item, int stockNo, int btItemCount, Address unused)> SetAttachMentValue{}; // SetAttachMentValue__FiisP11ATTACH_LIST
    inline constexpr Function<0x2260b0, int(Address attachList)> GetAttachVolumeForMsg{}; // GetAttachVolumeForMsg__FP11ATTACH_LIST
    inline constexpr Function<0x226110, void(int textureBlock, int dungeon, int lastFloor)> InitDunEnterMenu{}; // InitDunEnterMenu__Fiii
    inline constexpr Function<0x226520, void()> ExitDunEnterMenu{}; // ExitDunEnterMenu__Fv
    inline constexpr Function<0x226590, int()> DunEnterMenuLoop{}; // DunEnterMenuLoop__Fv
    inline constexpr Function<0x226620, int()> DunEnterMenuKey{}; // DunEnterMenuKey__Fv
    inline constexpr Function<0x226d10, void()> DunEnterDraw{}; // DunEnterDraw__Fv
    inline constexpr Function<0x227250, void(int x, int y, int alpha)> DunEnterBoardWaku{}; // DunEnterBoardWaku__Fiii
    inline constexpr Function<0x227700, void(int x, int y, int alpha)> DunEnterBoard{}; // DunEnterBoard__Fiii
    inline constexpr Function<0x227ec0, void(int x, int y, int top, int bottom, int kills, int alpha)> DrawEnemyNum{}; // DrawEnemyNum__Fiiiiii
    inline constexpr Function<0x228020, void(int kill2, int x, int y, int top, int bottom, int alpha)> DrawGetAtoraNumBoard{}; // DrawGetAtoraNumBoard__Fiiiiii
    inline constexpr Function<0x228270, void(int x, int r5, int top, int bottom, int atla, int alpha)> DrawDunNumberClip{}; // DrawDunNumberClip__Fiiiiii
    inline constexpr Function<0x228350, void(int alpha)> DrawDunEnterBack{}; // DrawDunEnterBack__Fi
    inline constexpr Function<0x2283f0, void(int x, int y, int floor2, int top, int bottom, int alpha)> DrawDunEnterFloorName{}; // DrawDunEnterFloorName__Fiiiiii
    inline constexpr Function<0x228680, void(Address ccBuffer, int ccCursor, Address place, int itemFlag)> StartQuickChange{}; // StartQuickChange__FP1iPii
    inline constexpr Function<0x228bb0, int()> CharaChangeLoop{}; // CharaChangeLoop__Fv
    inline constexpr Function<0x228e90, int()> CharaChangeKey{}; // CharaChangeKey__Fv
    inline constexpr Function<0x229740, void()> CharaChangeDraw{}; // CharaChangeDraw__Fv
    inline constexpr Function<0x22a210, int(Address menuModelBuffer)> DngActItemModelReadStart{}; // DngActItemModelReadStart__FP1
    inline constexpr Function<0x22a390, int(int keepModel)> DngActItemModelBuild{}; // DngActItemModelBuild__Fi
    inline constexpr Function<0x22a5a0, void()> DngActiveItemTextureCopy{}; // DngActiveItemTextureCopy__Fv
    inline constexpr Function<0x22a6b0, void()> DngActiveWeaponTextureCopy{}; // DngActiveWeaponTextureCopy__Fv
    inline constexpr Function<0x22a7e0, int(Address weaponHave)> GetWeaponMsgNo{}; // GetWeaponMsgNo__FP11WEAPON_HAVE
    inline constexpr Function<0x22a840, int(int item)> GetWeaponMsgNo2{}; // GetWeaponMsgNo2__Fi
    inline constexpr Function<0x22a880, void(int x, int y, Address weaponHave, int holeScale, int alpha)> DrawWepAttach{}; // DrawWepAttach__FiiP11WEAPON_HAVEii
    inline constexpr Function<0x22aa40, int(int stackInt, int village)> GetAtraTipNowHave{}; // GetAtraTipNowHave__Fii
    inline constexpr Function<0x22abc0, int(Float whp)> GetDispVolumeForFloat{}; // GetDispVolumeForFloat__Ff
    inline constexpr Function<0x22ac30, int(int item, Address buffer2)> InitItemPolygonView{}; // InitItemPolygonView__FiP1
    inline constexpr Function<0x22ad20, int()> EnterItemPolygonView{}; // EnterItemPolygonView__Fv
    inline constexpr Function<0x22af40, void()> LocalDrawItemPolygonView{}; // LocalDrawItemPolygonView__Fv
    inline constexpr Function<0x22b1b0, void()> DrawItemPolygonView{}; // DrawItemPolygonView__Fv
    inline constexpr Function<0x22b1f0, int(int select2)> ConvDebugSelectToExcelListNo{}; // ConvDebugSelectToExcelListNo__Fi
    inline constexpr Function<0x22b240, int()> DebugItemGetKey{}; // DebugItemGetKey__Fv
    inline constexpr Function<0x22b5b0, void()> DebugItemGetDraw{}; // DebugItemGetDraw__Fv
    inline constexpr Function<0x22b7c0, void(int item)> DrawItemDataView{}; // DrawItemDataView__Fi
    inline constexpr Function<0x22b9f0, int()> GetMenuTextureDir{}; // GetMenuTextureDir__Fv
    inline constexpr Function<0x22ba00, int()> GetMenuLangFlag{}; // GetMenuLangFlag__Fv
    inline constexpr Function<0x22ba10, int(int language)> GetNowSelectLanguage{}; // GetNowSelectLanguage__Fi
    inline constexpr Function<0x22ba50, void(Address path)> GetPathReadDifferntLang{}; // GetPathReadDifferntLang__FPc
    inline constexpr Function<0x22bab0, int(Address fileName, Address dest)> LoadFileBGMenuData{}; // LoadFileBGMenuData__FPcP1
    inline constexpr Function<0x22bb40, void(Address fileName, Address readBuffer)> LoadFileMenuData{}; // LoadFileMenuData__FPcPUi
    inline constexpr Function<0x22bbb0, int(int initArg)> BtlMenuBufferSet{}; // BtlMenuBufferSet__Fi
    inline constexpr Function<0x22bc00, int(Address address)> MenuCalcBufAlignment{}; // MenuCalcBufAlignment__FP1
    inline constexpr Function<0x22bc40, int()> GetAtoraMaxVillage{}; // GetAtoraMaxVillage__Fv
    inline constexpr Function<0x22bd10, int(int mapNo)> GetNowMapTransAtraMap{}; // GetNowMapTransAtraMap__Fi
    inline constexpr Function<0x22bdf0, void(Address camera2)> MenuWorldTrans{}; // MenuWorldTrans__FP7CCamera
    inline constexpr Function<0x22be90, void(int alpha, Address drawFunction)> MenuPolygonDraw{}; // MenuPolygonDraw__FiPFv_v
    inline constexpr Function<0x22c020, void(Address frame2, Address intVector)> Get3DPosTo2DPos{}; // Get3DPosTo2DPos__FP6CFramePi
    inline constexpr Function<0x22c090, int(int menuLanguage, int unused)> GetMenuCommonFontW{}; // GetMenuCommonFontW__Fii
    inline constexpr Function<0x22c0d0, void(Address clsMes, int right)> GetMenuCommonPutXY{}; // GetMenuCommonPutXY__FP6ClsMesi
    inline constexpr Function<0x22c140, void(int menuNo, Address packFile)> InitMenuMesSet{}; // InitMenuMesSet__FiPs
    inline constexpr Function<0x22cea0, void(Address clsMes, int x, int y)> DrawMenuClsMes{}; // DrawMenuClsMes__FP6ClsMesii
    inline constexpr Function<0x22cef0, void(int se)> ComMenuSePlay{}; // ComMenuSePlay__Fi
    inline constexpr Function<0x22cf20, void(Address texture, Address intRect, Address intRect2, int alpha)> DrawMenu2DSprite{}; // DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>i
    inline constexpr Function<0x22cf90, void(Address texture, Address intRect, Address intRect2, int cellValue, int cellValue2, int blue, int alpha)> DrawMenu2DSprite2{}; // DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>UcUcUci
    inline constexpr Function<0x22d030, void(Address texture, Address intRect, Address intRect2, Address spriteRgba, Address spriteRgba2, Address spriteRgba3, Address spriteRgba4)> DrawMenu2DSprite3{}; // DrawMenu2DSprite__FP8CTexture8CRect<i>8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA
    inline constexpr Function<0x22d0e0, void(int i)> MenuTextureReload{}; // MenuTextureReload__Fi
    inline constexpr Function<0x22d130, void(Address textures)> MenuTextureDelete{}; // MenuTextureDelete__FPi
    inline constexpr Function<0x22d1b0, int(int x, int y, int z, int h)> AllFillBoxForMenu{}; // AllFillBoxForMenu__FUcUcUcUc
    inline constexpr Function<0x22d280, int(int frames)> AllFadeForMenu{}; // AllFadeForMenu__Fi
    inline constexpr Function<0x22d2b0, void(int shade, int stepFrames)> FrameImageDraw{}; // FrameImageDraw__Fii
    inline constexpr Function<0x22d3d0, void(Address intRect, Address spriteRgba, Address spriteRgba2, Address spriteRgba3, Address spriteRgba4)> DrawMenuColorGradation{}; // DrawMenuColorGradation__FR8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA
    inline constexpr Function<0x22d450, void(Address intRect, Address spriteRgba, Address spriteRgba2)> DrawMenuSideGradation{}; // DrawMenuSideGradation__FR8CRect<i>P6spRGBAP6spRGBA
    inline constexpr Function<0x22d4c0, void(int x, int y, int top, int bottom, int scale)> DrawDontSetItemMark{}; // DrawDontSetItemMark__Fiiiii
    inline constexpr Function<0x22d5a0, void(int item, int x, int y, int top, int bottom, int alpha, int item2)> DrawIconParts{}; // DrawIconParts__Fiiiiiii
    inline constexpr Function<0x22d780, void(int x, int y, int top, int bottom, int item, int item2, int alpha, int weapon)> DrawAttachNumberOrWeapon{}; // DrawAttachNumberOrWeapon__Fiiiiiiii
    inline constexpr Function<0x22d9f0, void(int w, int w2, int x, int w3, Address name, int fromRight)> FadeTexX{}; // FadeTexX__FiiiiPci
    inline constexpr Function<0x22dd90, Pointer<CTexture>(int item, Address u, Address v)> RetCTex{}; // RetCTex__FsRiRi
    inline constexpr Function<0x22de80, void(Address y, Address v, Address height, int top, int bottom)> MenuTextureClip{}; // MenuTextureClip__FRiRiRiii
    inline constexpr Function<0x22df00, int(int number)> GetNumberKeta{}; // GetNumberKeta__Fi
    inline constexpr Function<0x22df40, Pointer<MenuIconInfo>(int i)> GetMenuIconInfo{}; // GetMenuIconInfo__Fi
    inline constexpr Function<0x22dfa0, void(int x, int y, int selectedIcon, int iconSize, int shade, int alpha)> DrawMainMenuIcon{}; // DrawMainMenuIcon__Fiiiiii
    inline constexpr Function<0x22e180, void(int x, int topY, int width, int height, int alpha)> DrawMenuVibeItem{}; // DrawMenuVibeItem__Fiiiii
    inline constexpr Function<0x22e310, int(Address out, Address out2, Address out3, Address out4)> GetMainMenuRightHelpWinLangOffset{}; // GetMainMenuRightHelpWinLangOffset__FRfRfRfRf
    inline constexpr Function<0x22e3c0, int(Address out, Address out2)> GetMainMenuRightHelpMsgLangOffset{}; // GetMainMenuRightHelpMsgLangOffset__FRiRi
    inline constexpr Function<0x22e440, void(Address menuHaveData)> InitHaveData{}; // InitHaveData__FP9IHAVEITEM
    inline constexpr Function<0x22e470, void(Address weaponHave)> InitHaveWep{}; // InitHaveWep__FP11WEAPON_HAVE
    inline constexpr Function<0x22e4b0, void(Address attachList)> InitHaveAttach{}; // InitHaveAttach__FP11ATTACH_LIST
    inline constexpr Function<0x22e4e0, void(Address a, Address b)> MenuDataSwap2{}; // MenuDataSwap__FPsPs
    inline constexpr Function<0x22e510, void(Address shopHaveItems, Address b)> MenuDataSwap3{}; // MenuDataSwap__FPiPi
    inline constexpr Function<0x22e540, void(Address weaponHave, Address weaponHave2)> MenuDataSwap4{}; // MenuDataSwap__FP11WEAPON_HAVEP11WEAPON_HAVE
    inline constexpr Function<0x22e5d0, void(Address attachList, Address attachList2)> MenuDataSwap5{}; // MenuDataSwap__FP11ATTACH_LISTP11ATTACH_LIST
    inline constexpr Function<0x22e660, void(Address itemPack)> SetMenuTrushMark{}; // SetMenuTrushMark__FP9ITEM_PACK
    inline constexpr Function<0x22e710, void()> DeleteMenuTrushMark{}; // DeleteMenuTrushMark__Fv
    inline constexpr Function<0x22e740, void(Address pbWeapons, Address pbBoard, int page, int tab)> InitPersonalBoardMode{}; // InitPersonalBoardMode__FP11CUserStatusP14PERSONAL_BOARDii
    inline constexpr Function<0x22e9b0, int()> BoardModeChangeKey{}; // BoardModeChangeKey__Fv
    inline constexpr Function<0x22eae0, void()> PersonalBoardLimmitCheck{}; // PersonalBoardLimmitCheck__Fv
    inline constexpr Function<0x22ec80, int()> PersonalBoardKeySub{}; // PersonalBoardKeySub__Fv
    inline constexpr Function<0x22ef60, int()> PersonalBoardKey{}; // PersonalBoardKey__Fv
    inline constexpr Function<0x22ef90, int(Address haveItem, int item)> PersonalBoardItemPush{}; // PersonalBoardItemPush__FP9IHAVEITEMi
    inline constexpr Function<0x22f0a0, int(Address menuHaveData, int fromSlot)> PersonalBoardWeaponPush{}; // PersonalBoardWeaponPush__FP9IHAVEITEMi
    inline constexpr Function<0x22f3f0, int(Address haveItem, int fromSlot)> PersonalBoardAttachPush{}; // PersonalBoardAttachPush__FP9IHAVEITEMi
    inline constexpr Function<0x22f4d0, int(int cursor)> PersonalBoardItemGetorSwap{}; // PersonalBoardItemGetorSwap__Fi
    inline constexpr Function<0x22f550, void()> PersonalBoardItemCancel{}; // PersonalBoardItemCancel__Fv
    inline constexpr Function<0x22f760, int(int kind)> PersonalRetMax{}; // PersonalRetMax__Fi
    inline constexpr Function<0x22f7d0, void(int x, int y, int kind, int alpha, int unused)> DrawPersonalBoard{}; // DrawPersonalBoard__Fiiiii
    inline constexpr Function<0x22f9d0, void(int x, int r5, int top, int bottom, int scale)> DrawNowEquipWeaponMark{}; // DrawNowEquipWeaponMark__Fiiiii
    inline constexpr Function<0x22fad0, void(int kind, int count2, int x, int y, int z, int alpha, int scale)> CommonIconDraw{}; // CommonIconDraw__Fiiiiiii
    inline constexpr Function<0x22ffc0, void(int x, int y, Address texture, int alpha)> PersonalBoardDrawWaku{}; // PersonalBoardDrawWaku__FiiP8CTexturei
    inline constexpr Function<0x230140, void(int chosen, int personalRetMax, int x, int y, Address texture, int alpha)> PersonalBoardOptionDraw{}; // PersonalBoardOptionDraw__FiiiiP8CTexturei
    inline constexpr Function<0x230210, void(int chosen, int x, int y, Address tex, int offset2, int alpha)> PersonalBoardTagDraw{}; // PersonalBoardTagDraw__FiiiP8CTextureii
    inline constexpr Function<0x230720, void(int personalRetMax, int x, int y, Address barY, int goodsFirstRow, Address texture, int alpha)> PersonalBoardScrlBarDraw{}; // PersonalBoardScrlBarDraw__FiiiRfUcP8CTexturei
    inline constexpr Function<0x2309c0, void(int personalRetMax, int x, int y, Address texture, int alpha)> PersonalBoardMaxDraw{}; // PersonalBoardMaxDraw__FiiiP8CTexturei
    inline constexpr Function<0x230c00, void(int x, int r5, int top, int bottom, int rows, Address texture, int alpha)> DrawPersonalBoardBase{}; // DrawPersonalBoardBase__FiiiiiP8CTexturei
    inline constexpr Function<0x230dc0, void(int boardKind, int personalRetMax, int x, int bagScrollY, int top, int bottom, Address texture, int alpha)> DrawPerBoardDraw{}; // DrawPerBoardDraw__FiiiiiiP8CTexturei
    inline constexpr Function<0x231060, void(int x, int y, int alpha)> CommonTrushDraw{}; // CommonTrushDraw__Fiii
    inline constexpr Function<0x2311a0, int(int item)> IsEnableTrushThrow{}; // IsEnableTrushThrow__Fi
    inline constexpr Function<0x231360, void(int x, int topY, int money, int alpha)> CommonMoneyBoardDraw{}; // CommonMoneyBoardDraw__Fiiii
    inline constexpr Function<0x2314e0, int(int bagTab, int item)> SearchBoardNowPosItemExist{}; // SearchBoardNowPosItemExist__Fii
    inline constexpr Function<0x2315c0, int(int item, Address boardKind)> GetBoardSpace{}; // GetBoardSpace__FiPi
    inline constexpr Function<0x2317c0, void(Address itemPack, int count2, int count3)> SwapItem{}; // SwapItem__FP9ITEM_PACKii
    inline constexpr Function<0x231800, int(int item, int item2)> CompItem{}; // CompItem__Fii
    inline constexpr Function<0x231920, int(Address itemPack)> SeitonItemBoardSub{}; // SeitonItemBoardSub__FP9ITEM_PACK
    inline constexpr Function<0x231a40, void(Address itemPack)> SeitonItemBoard{}; // SeitonItemBoard__FP9ITEM_PACK
    inline constexpr Function<0x231ad0, int(int itemId)> GetAttachKind{}; // GetAttachKind__Fi
    inline constexpr Function<0x231b70, int(Address attachList, Address attachList2)> CompAttach{}; // CompAttach__FP11ATTACH_LISTP11ATTACH_LIST
    inline constexpr Function<0x231c70, int(Address attachList)> SeitonAttachBoardSub{}; // SeitonAttachBoardSub__FP11ATTACH_LIST
    inline constexpr Function<0x231d90, void(Address attachList)> SeitonAttachBoard{}; // SeitonAttachBoard__FP11ATTACH_LIST
    inline constexpr Function<0x231e20, int(int item)> WhatIsKindofItem{}; // WhatIsKindofItem__Fi
    inline constexpr Function<0x231e90, int(int item)> WhoIsWeaponEquip{}; // WhoIsWeaponEquip__Fi
    inline constexpr Function<0x231f10, int(int item)> GetWeaponHoleNum{}; // GetWeaponHoleNum__Fi
    inline constexpr Function<0x231fd0, int(Address weaponHave)> GetNowWeaponAttachNum{}; // GetNowWeaponAttachNum__FP11WEAPON_HAVE
    inline constexpr Function<0x232080, int(Address weaponHave)> GetWeaponMaxExp{}; // GetWeaponMaxExp__FP11WEAPON_HAVE
    inline constexpr Function<0x232130, int(int items, Address itemPack)> GetNowItemNum{}; // GetNowItemNum__FsP9ITEM_PACK
    inline constexpr Function<0x2321c0, void(int items, Address itemPack)> DeleteItemAfterUseItem{}; // DeleteItemAfterUseItem__FsP9ITEM_PACK
    inline constexpr Function<0x232290, int(int bagTab, Address out)> GetNowModeMaxNum{}; // GetNowModeMaxNum__FiPi
    inline constexpr Function<0x232490, void(int weaponId, Address weaponHave)> WepDataListToHaveCopy{}; // WepDataListToHaveCopy__FiP11WEAPON_HAVE
    inline constexpr Function<0x232650, void(int item, Address attachList)> AttachDataListToHaveCopy{}; // AttachDataListToHaveCopy__FiP11ATTACH_LIST
    inline constexpr Function<0x2326c0, int(int item)> ItemDataToHaveCopy{}; // ItemDataToHaveCopy__Fi
    inline constexpr Function<0x2327d0, void(Address texture, int x, int y, int alpha)> DrawFullSizePicture{}; // DrawFullSizePicture__FP8CTextureiii
    inline constexpr Function<0x232830, void()> EastKingTextureEnter{}; // EastKingTextureEnter__Fv
    inline constexpr Function<0x232c60, void()> EastKingMsgDraw{}; // EastKingMsgDraw__Fv
    inline constexpr Function<0x232e00, void()> GetPrevEastKingSndVol{}; // GetPrevEastKingSndVol__Fv
    inline constexpr Function<0x232e30, void(int which, Address record, Address buffer2)> InitEastKingEvent{}; // InitEastKingEvent__FiPiP1
    inline constexpr Function<0x232fe0, int()> EastKingEventKey{}; // EastKingEventKey__Fv
    inline constexpr Function<0x233340, void()> EastKingEventDraw{}; // EastKingEventDraw__Fv
    inline constexpr Function<0x233520, int()> GetNowManualPartTgaNum{}; // GetNowManualPartTgaNum__Fv
    inline constexpr Function<0x233560, int()> GetGameFlagForManualMenu{}; // GetGameFlagForManualMenu__Fv
    inline constexpr Function<0x2335d0, int()> ManualImgLoad{}; // ManualImgLoad__Fv
    inline constexpr Function<0x233780, int()> ManualImgEnter{}; // ManualImgEnter__Fv
    inline constexpr Function<0x233a90, void()> DrawPrevNextCursor{}; // DrawPrevNextCursor__Fv
    inline constexpr Function<0x233be0, void()> DrawManualMsg{}; // DrawManualMsg__Fv
    inline constexpr Function<0x233dd0, void(Address textures, Address buffer2)> InitMenuManual{}; // InitMenuManual__FPiP1
    inline constexpr Function<0x233f00, int()> SetManualMsgBuffer{}; // SetManualMsgBuffer__Fv
    inline constexpr Function<0x234490, void()> ExitManualMenu{}; // ExitManualMenu__Fv
    inline constexpr Function<0x234520, int()> GetNowManualMenuMode{}; // GetNowManualMenuMode__Fv
    inline constexpr Function<0x234530, int()> MenuManualKey{}; // MenuManualKey__Fv
    inline constexpr Function<0x234cd0, void()> MenuManualDraw{}; // MenuManualDraw__Fv
    inline constexpr Function<0x234fe0, int(int elementValues, int elementValues2)> BuildMenuCompVolume{}; // BuildMenuCompVolume__Fcc
    inline constexpr Function<0x235050, int(int have, int needed)> BuildMenuCompVolume2{}; // BuildMenuCompVolume__Fss
    inline constexpr Function<0x2350c0, int(Address weaponHave, Address weaponHave2)> CompareBuildUpModelData2{}; // CompareBuildUpModelData2__FP11WEAPON_HAVEP11WEAPON_HAVE
    inline constexpr Function<0x235210, int(int weaponIndex)> IsLastWeapon{}; // IsLastWeapon__Fi
    inline constexpr Function<0x2352c0, int(int item)> IsNotBuildUpWeapon{}; // IsNotBuildUpWeapon__Fi
    inline constexpr Function<0x235320, void(Address weaponHave, int item)> SetWeaponBuildValue{}; // SetWeaponBuildValue__FP11WEAPON_HAVEi
    inline constexpr Function<0x2353a0, void(Address weaponBuildUpList, Address weaponHave)> EnableBuildUpModelSpecial{}; // EnableBuildUpModelSpecial__FP16WEP_BUILDUP_INFOP11WEAPON_HAVE
    inline constexpr Function<0x235480, void(Address weaponBuildUpList, Address weaponHave)> EnableBuildUpModel{}; // EnableBuildUpModel__FP16WEP_BUILDUP_INFOP11WEAPON_HAVE
    inline constexpr Function<0x235650, void(Address self)> CMenuItemStep_Initialize{}; // Initialize__13CMenuItemStepFv
    inline constexpr Function<0x2356d0, void(Address self, int frames)> CMenuItemStep_LoopStep{}; // LoopStep__13CMenuItemStepFi
    inline constexpr Function<0x235720, void(Address self)> CMenuItemStep_CheckItemVolume{}; // CheckItemVolume__13CMenuItemStepFv
    inline constexpr Function<0x235a10, void(Address attachList, Address attachList2, Float rate)> AttachMentValuePlus{}; // AttachMentValuePlus__FP11ATTACH_LISTP11ATTACH_LISTf
    inline constexpr Function<0x235c00, void(Address weaponHave, Address weaponHave2, int cap, int unused)> WeaponLevelUpValueCalc{}; // WeaponLevelUpValueCalc__FP11WEAPON_HAVEP11WEAPON_HAVEii
    inline constexpr Function<0x236000, void(Address self, Address loadBuffer, int kind)> CWeaponLevelUp_CMenuEffectDataLoad{}; // CMenuEffectDataLoad__14CWeaponLevelUpFP1i
    inline constexpr Function<0x2361f0, void(Address self)> CWeaponLevelUp_Initialize{}; // Initialize__14CWeaponLevelUpFv
    inline constexpr Function<0x236280, void(Address self, Address weaponHave, Address character2, Address loadBuffer, int textureGroup)> CWeaponLevelUp_SetLevelUpValue{}; // SetLevelUpValue__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i
    inline constexpr Function<0x236770, void(Address self)> CWeaponLevelUp_SetLevelUpWeaponData{}; // SetLevelUpWeaponData__14CWeaponLevelUpFv
    inline constexpr Function<0x2368d0, void(Address self, Address weaponHave, Address character2, Address loadBuffer, int textureGroup)> CWeaponLevelUp_SetStatusBreak{}; // SetStatusBreak__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i
    inline constexpr Function<0x236c30, void(Address self, Address weaponHave, Address character2, Address loadBuffer, int textureGroup)> CWeaponLevelUp_SetBuildUp{}; // SetBuildUp__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i
    inline constexpr Function<0x236d00, void(Address self, Address weaponHave, Address character2, Address loadBuffer, int textureGroup)> CWeaponLevelUp_WepRecover{}; // WepRecover__14CWeaponLevelUpFP11WEAPON_HAVEP10CCharacterP1i
    inline constexpr Function<0x236d90, void(Address self, int x, int y, Address loadBuffer, int textureGroup, int kind)> CWeaponLevelUp_CureEffect{}; // CureEffect__14CWeaponLevelUpFiiP1ii
    inline constexpr Function<0x236e90, void(Address self)> CWeaponLevelUp_InitSnd{}; // InitSnd__14CWeaponLevelUpFv
    inline constexpr Function<0x236eb0, void(Address self, int bgmRestore, int bgmTarget, int bgmStep)> CWeaponLevelUp_SetSnd{}; // SetSnd__14CWeaponLevelUpFiii
    inline constexpr Function<0x236ef0, void(Address self)> CWeaponLevelUp_StepSnd{}; // StepSnd__14CWeaponLevelUpFv
    inline constexpr Function<0x236f90, void(Address self)> CWeaponLevelUp_CheckSnd{}; // CheckSnd__14CWeaponLevelUpFv
    inline constexpr Function<0x237010, void(Address self)> CWeaponLevelUp_Step{}; // Step__14CWeaponLevelUpFv
    inline constexpr Function<0x237930, void(Address self)> CWeaponLevelUp_Draw{}; // Draw__14CWeaponLevelUpFv
    inline constexpr Function<0x237ca0, void(Address self)> CWeaponLevelUp_DrawMes{}; // DrawMes__14CWeaponLevelUpFv
    inline constexpr Function<0x2380b0, int(Address self)> CMenuIconAutoGet_IsMoveIcon{}; // IsMoveIcon__16CMenuIconAutoGetFv
    inline constexpr Function<0x2380f0, int(Address self, int item)> CMenuIconAutoGet_IsSameItem{}; // IsSameItem__16CMenuIconAutoGetFi
    inline constexpr Function<0x238130, int(Address self, int target, int item)> CMenuIconAutoGet_GetMoveIconGole{}; // GetMoveIconGole__16CMenuIconAutoGetFii
    inline constexpr Function<0x238180, int(Address self)> CMenuIconAutoGet_GetSpace{}; // GetSpace__16CMenuIconAutoGetFv
    inline constexpr Function<0x2381d0, void(Address self)> CMenuIconAutoGet_IconAutoMove{}; // IconAutoMove__16CMenuIconAutoGetFv
    inline constexpr Function<0x238360, void(Address self, int icon, int target, int item, int uses, Float x, Float y)> CMenuIconAutoGet_IconMoveTarSet{}; // IconMoveTarSet__16CMenuIconAutoGetFiiiiff
    inline constexpr Function<0x238390, void(Address self)> CMenuIconAutoGet_IconAutoMoveDraw{}; // IconAutoMoveDraw__16CMenuIconAutoGetFv
    inline constexpr Function<0x238450, void()> GlobalNameInit{}; // GlobalNameInit__Fv
    inline constexpr Function<0x2384a0, void(int chara2, int textureBlock, Address openingBookBuffer)> InitNameRegist{}; // InitNameRegist__FiiP1
    inline constexpr Function<0x238630, void()> ExitNameEnterFunc{}; // ExitNameEnterFunc__Fv
    inline constexpr Function<0x2386a0, Pointer<CTexture>(Address values, int language, Address out, Address out2)> GetNameTextureInfo{}; // GetNameTextureInfo__FPP8CTextureiRiRi
    inline constexpr Function<0x238760, void(int chara2, int x, int y, int color, int alpha)> DrawCharaName{}; // DrawCharaName__Fiiiii
    inline constexpr Function<0x238880, void(int x, int y, int size, int alpha2, int alpha)> DrawNameRegiWaku{}; // DrawNameRegiWaku__Fiiiii
    inline constexpr Function<0x238a70, void(int x, int y, int alpha2, int alpha)> DrawCharaNameUp{}; // DrawCharaNameUp__Fiiii
    inline constexpr Function<0x2390a0, void(int x, int y, int color, int alpha)> DrawNameTemplete{}; // DrawNameTemplete__Fiiii
    inline constexpr Function<0x2399d0, int(Address nameEnterName, Address charaName)> NameCompare{}; // NameCompare__FPsPs
    inline constexpr Function<0x239a40, int()> CheckName{}; // CheckName__Fv
    inline constexpr Function<0x239ba0, void()> NameEnterDraw{}; // NameEnterDraw__Fv
    inline constexpr Function<0x23a840, int()> NameEnterKey{}; // NameEnterKey__Fv
    inline constexpr Function<0x23c770, void(int chara2)> NameDefaultSet{}; // NameDefaultSet__Fi
    inline constexpr Function<0x23c880, int(int column, int unused, int code)> GetFontLRTumeW{}; // GetFontLRTumeW__Fiii
    inline constexpr Function<0x23c900, void(int x, int y, Address codes, Address values, int alpha)> CharaSelectNameDraw2{}; // CharaSelectNameDraw2__FiiPsPP8CTexturei
    inline constexpr Function<0x23cb50, void(int x, int y, Address codes, Address textures, Address spriteRgba, Address spriteRgba2)> DrawSaveBoardCharaName2{}; // DrawSaveBoardCharaName2__FiiPsPP8CTexture6spRGBA6spRGBA
    inline constexpr Function<0x23cde0, int(int chara2)> GetMsgLengthCharaName{}; // GetMsgLengthCharaName__Fi
    inline constexpr Function<0x23ce60, void(Address readBuffer, Address values)> InitOpeningBook{}; // InitOpeningBook__FP1Pi
    inline constexpr Function<0x23cf10, int()> OpeningBookKey{}; // OpeningBookKey__Fv
    inline constexpr Function<0x23d580, void()> OpeningBookDraw{}; // OpeningBookDraw__Fv
    inline constexpr Function<0x23d6c0, int(Address text)> runerror{}; // runerror__FPCc
    inline constexpr Function<0x23d710, int()> stkoverflow{}; // stkoverflow__Fv
    inline constexpr Function<0x23d740, int(uint64_t packed, Address scriptFunction)> chk_int{}; // chk_int__F12RS_STACKDATAP8funcdata
    inline constexpr Function<0x23d7b0, int(uint64_t v)> is_true{}; // is_true__F12RS_STACKDATA
    inline constexpr Function<0x23d7f0, void()> divby0error{}; // divby0error__Fv
    inline constexpr Function<0x23d820, void()> modby0error{}; // modby0error__Fv
    inline constexpr Function<0x23d850, void(Address args, int argCount)> print2{}; // print__FP12RS_STACKDATAi
    inline constexpr Function<0x23d940, Pointer<CRunScript>(Address self)> CRunScript_construct{}; // __ct__10CRunScriptFv
    inline constexpr Function<0x23d980, void(Address self)> CRunScript_check_stack{}; // check_stack__10CRunScriptFv
    inline constexpr Function<0x23d9c0, void(Address self, uint64_t data)> CRunScript_push{}; // push__10CRunScriptF12RS_STACKDATA
    inline constexpr Function<0x23da10, void(Address self, int operand)> CRunScript_push_int{}; // push_int__10CRunScriptFi
    inline constexpr Function<0x23da60, void(Address self, Address text)> CRunScript_push_str{}; // push_str__10CRunScriptFPc
    inline constexpr Function<0x23dac0, void(Address self, Address scriptStackData)> CRunScript_push_ptr{}; // push_ptr__10CRunScriptFP12RS_STACKDATA
    inline constexpr Function<0x23db20, void(Address self, Float operand)> CRunScript_push_float{}; // push_float__10CRunScriptFf
    inline constexpr Function<0x23db80, void(Address result, Address self)> CRunScript_pop{}; // pop__10CRunScriptFv
    inline constexpr Function<0x23dbb0, int(Address self, Address curFunc, Address returnCode)> CRunScript_call_func{}; // call_func__10CRunScriptFP8funcdataP8vmcode_t
    inline constexpr Function<0x23dcc0, int(Address self)> CRunScript_ret_func{}; // ret_func__10CRunScriptFv
    inline constexpr Function<0x23dd00, void(Address self, Address args, int count2)> CRunScript_ext{}; // ext__10CRunScriptFP12RS_STACKDATAi
    inline constexpr Function<0x23ddc0, void(Address self, Address program, Address stackBase, int stackSize, Address callStackBase, int callStackSize)> CRunScript_load{}; // load__10CRunScriptFP14RS_PROG_HEADERP12RS_STACKDATAiP11RS_CALLDATAi
    inline constexpr Function<0x23de10, void(Address self, Address program)> CRunScript_reload{}; // reload__10CRunScriptFP14RS_PROG_HEADER
    inline constexpr Function<0x23de30, void(Address self, Address extTable, int extCount)> CRunScript_ext_func{}; // ext_func__10CRunScriptFPPFP12RS_STACKDATAi_ii
    inline constexpr Function<0x23de40, void(Address self)> CRunScript_resume{}; // resume__10CRunScriptFv
    inline constexpr Function<0x23de70, int(Address self, int id)> CRunScript_run{}; // run__10CRunScriptFi
    inline constexpr Function<0x23dff0, int(Address self, int id)> CRunScript_check_program{}; // check_program__10CRunScriptFi
    inline constexpr Function<0x23e050, void(Address self)> CRunScript_skip{}; // skip__10CRunScriptFv
    inline constexpr Function<0x23e080, void(Address self, Address pc)> CRunScript_exe{}; // exe__10CRunScriptFP8vmcode_t
    inline constexpr Function<0x23f590, void(Address self)> CStockItem_Initialize{}; // Initialize__10CStockItemFv
    inline constexpr Function<0x23f600, int(Address self, int attachment, int bagTab)> CStockItem_SearchSpace{}; // SearchSpace__10CStockItemFii
    inline constexpr Function<0x23f6c0, void(Address self, int count2, Address itemNo, Address itemCount)> CStockItem_SetItemToPos{}; // SetItemToPos__10CStockItemFiPsPs
    inline constexpr Function<0x23f6f0, void(Address self, int count2, Address out, Address out2)> CStockItem_GetItemInfo{}; // GetItemInfo__10CStockItemFiPsPs
    inline constexpr Function<0x23f710, void(Address self, int cursor, Address weaponHave)> CStockItem_SetWepToPos{}; // SetWepToPos__10CStockItemFiP11WEAPON_HAVE
    inline constexpr Function<0x23f790, void(Address self, int cursor, Address weaponHave)> CStockItem_GetWeaponInfo{}; // GetWeaponInfo__10CStockItemFiP11WEAPON_HAVE
    inline constexpr Function<0x23f7d0, void(Address self, int cursor, Address attachList)> CStockItem_SetAttachToPos{}; // SetAttachToPos__10CStockItemFiP11ATTACH_LIST
    inline constexpr Function<0x23f850, void(Address self, int cursor, Address attachList)> CStockItem_GetAttachInfo{}; // GetAttachInfo__10CStockItemFiP11ATTACH_LIST
    inline constexpr Function<0x23f890, int(Address self, int itemId)> CStockItem_SearchItem{}; // SearchItem__10CStockItemFi
    inline constexpr Function<0x23fa20, int(int item, int item2)> CompChargeItem{}; // CompChargeItem__Fii
    inline constexpr Function<0x23fb40, int(Address self)> CStockItem_SeitonChargeItemBoardSub{}; // SeitonChargeItemBoardSub__10CStockItemFv
    inline constexpr Function<0x23fc70, void(Address self)> CStockItem_SeitonItem{}; // SeitonItem__10CStockItemFv
    inline constexpr Function<0x23fcf0, int(Address attachList, Address attachList2)> CompChargeAttach{}; // CompChargeAttach__FP11ATTACH_LISTP11ATTACH_LIST
    inline constexpr Function<0x23fdf0, int(Address attachList)> SeitonAttachBoardSub2{}; // SeitonAttachBoardSub__FP11ATTACH_LIST
    inline constexpr Function<0x23ff10, void(Address self)> CStockItem_SeitonAttach{}; // SeitonAttach__10CStockItemFv
    inline constexpr Function<0x23ff90, int(Address self, int space)> CStockItem_GetNowModeSpace{}; // GetNowModeSpace__10CStockItemFi
    inline constexpr Function<0x240050, int(Float chance)> rand_check{}; // rand_check__Ff
    inline constexpr Function<0x2400e0, int()> GetActCnt{}; // GetActCnt__Fv
    inline constexpr Function<0x240130, int()> GetActCnt2{}; // GetActCnt2__Fv
    inline constexpr Function<0x240180, int(Address self)> CFish_FindFood{}; // FindFood__5CFishFv
    inline constexpr Function<0x240250, int(Address self)> CFish_EatFood{}; // EatFood__5CFishFv
    inline constexpr Function<0x240310, int(Address self)> CFish_BiteHook{}; // BiteHook__5CFishFv
    inline constexpr Function<0x2403d0, int(Address self)> CFish_LeaveFood{}; // LeaveFood__5CFishFv
    inline constexpr Function<0x240420, int(Address self)> CFish_LeaveHook{}; // LeaveHook__5CFishFv
    inline constexpr Function<0x240470, void(Address self, Address cpoly2, int cpolyCount)> CFish_SetCPoly{}; // SetCPoly__5CFishFP6CCPolyi
    inline constexpr Function<0x240480, void(Address self)> CFish_Step{}; // Step__5CFishFv
    inline constexpr Function<0x240c70, void(Address self)> CFish_Draw{}; // Draw__5CFishFv
    inline constexpr Function<0x240cd0, void(Address self, int foodKind, Address pos, Float foodRange)> CFish_SetFoodPos{}; // SetFoodPos__5CFishFiPff
    inline constexpr Function<0x240d20, void(Address self)> CFish_SetAngleMode{}; // SetAngleMode__5CFishFv
    inline constexpr Function<0x240d40, void(Address self)> CFish_SetBattleMode{}; // SetBattleMode__5CFishFv
    inline constexpr Function<0x240d60, void(Address self)> CFish_SetScale{}; // SetScale__5CFishFv
    inline constexpr Function<0x240e80, int(Address self)> CFish_GetFP{}; // GetFP__5CFishFv
    inline constexpr Function<0x240f40, void(Address self, int firstModelMotionNo, int firstModelMotionFlags)> CFish_SetMotion{}; // SetMotion__5CFishFii
    inline constexpr Function<0x240f70, void(Address self, Address position)> CFish_SetPosition{}; // SetPosition__5CFishFPf
    inline constexpr Function<0x240fd0, void(Address self, Address out)> CFish_GetPosition{}; // GetPosition__5CFishFPf
    inline constexpr Function<0x241000, void(Address self, Address rotation)> CFish_SetRotation{}; // SetRotation__5CFishFPf
    inline constexpr Function<0x241060, void(Address self, Address xyz)> CFish_GetRotation{}; // GetRotation__5CFishFPf
    inline constexpr Function<0x241090, void(Address self, Address parent)> CFish_SetReference{}; // SetReference__5CFishFP6CFrame
    inline constexpr Function<0x2410f0, void(Address self)> CFish_DeleteReference{}; // DeleteReference__5CFishFv
    inline constexpr Function<0x241140, void(Address self)> CFish_Initialize{}; // Initialize__5CFishFv
    inline constexpr Function<0x2411e0, void(Address fish, int kind, int textureGroup, Address alloc, int a4)> LoadFish{}; // LoadFish__FP5CFishiiP14CDataAlloc2<1>i
    inline constexpr Function<0x2412e0, int(int fishNo)> GetFishFileName{}; // GetFishFileName__Fi
    inline constexpr Function<0x241320, void(Float fromFrame, Float toFrame, Float motionFrame, int se)> sound_play{}; // sound_play__Ffffi
    inline constexpr Function<0x241370, void(int tagId, int tagKind)> basic_damage{}; // basic_damage__Fii
    inline constexpr Function<0x241450, void()> ToanKey_On{}; // ToanKey_On__Fv
    inline constexpr Function<0x241690, void()> ToanKey_Play{}; // ToanKey_Play__Fv
    inline constexpr Function<0x2430e0, void()> UngagaKey_On{}; // UngagaKey_On__Fv
    inline constexpr Function<0x243260, void()> UngagaKey_Play{}; // UngagaKey_Play__Fv
    inline constexpr Function<0x244050, void()> GoroKey_On{}; // GoroKey_On__Fv
    inline constexpr Function<0x244130, void()> GoroKey_Play{}; // GoroKey_Play__Fv
    inline constexpr Function<0x244b30, void()> LangsetInit{}; // LangsetInit__Fv
    inline constexpr Function<0x244c70, int()> LangsetLoop{}; // LangsetLoop__Fv
    inline constexpr Function<0x244d60, int()> LangsetProc{}; // LangsetProc__Fv
    inline constexpr Function<0x244e40, void()> LangsetDraw{}; // LangsetDraw__Fv
    inline constexpr Function<0x2451f0, int(Address self)> Fader_In{}; // In__5FaderFv
    inline constexpr Function<0x245240, int(Address self)> Fader_Out{}; // Out__5FaderFv
    inline constexpr Function<0x245270, int(Address self, int max)> Fader_Get{}; // Get__5FaderFi
    inline constexpr Function<0x29fe80, Pointer<CDataAlloc2>()> __sinit_dataset_cpp{}; // __sinit_dataset.cpp
    inline constexpr Function<0x29ff40, int()> __sinit_mglib_cpp{}; // __sinit_mglib.cpp
    inline constexpr Function<0x2a0050, int()> __sinit_main_cpp{}; // __sinit_main.cpp
    inline constexpr Function<0x2a00b0, Pointer<CTexture>()> __sinit_nowload_cpp{}; // __sinit_nowload.cpp
    inline constexpr Function<0x2a00f0, int()> __sinit_object_cpp{}; // __sinit_object.cpp
    inline constexpr Function<0x2a0120, Pointer<ClsMes>()> __sinit_sysmes_cpp{}; // __sinit_sysmes.cpp
    inline constexpr Function<0x2a0150, Pointer<CCandleEffect>()> __sinit_objanime_cpp{}; // __sinit_objanime.cpp
    inline constexpr Function<0x2a0190, void()> __sinit_ebattle_cpp{}; // __sinit_ebattle.cpp
    inline constexpr Function<0x2a01e0, Pointer<CTexture>()> __sinit_editetc_cpp{}; // __sinit_editetc.cpp
    inline constexpr Function<0x2a0210, Pointer<CDataAlloc2>()> __sinit_editloop_cpp{}; // __sinit_editloop.cpp
    inline constexpr Function<0x2a0750, Pointer<CRunScript>()> __sinit_editloop3_cpp{}; // __sinit_editloop3.cpp
    inline constexpr Function<0x2a0930, int()> __sinit_edit_in_cpp{}; // __sinit_edit_in.cpp
    inline constexpr Function<0x2a0b30, int()> __sinit_fishing_cpp{}; // __sinit_fishing.cpp
    inline constexpr Function<0x2a0c20, int()> __sinit_dbgimp_cpp{}; // __sinit_dbgimp.cpp
    inline constexpr Function<0x2a0c60, int()> __sinit_monstor_cpp{}; // __sinit_monstor.cpp
    inline constexpr Function<0x2a0ca0, Pointer<CDataAlloc2>()> __sinit_chargeshop_cpp{}; // __sinit_chargeshop.cpp
    inline constexpr Function<0x2a0ce0, int()> __sinit_dngmenu_cpp{}; // __sinit_dngmenu.cpp
    inline constexpr Function<0x2a0e00, Pointer<ClsMes>()> __sinit_menuetc_cpp{}; // __sinit_menuetc.cpp
    inline constexpr Function<0x2a0ec0, Pointer<CDataAlloc2>()> __sinit_menuetc2_cpp{}; // __sinit_menuetc2.cpp
    inline constexpr Function<0x2a0ef0, Pointer<ClsMes>()> __sinit_menuetc4_cpp{}; // __sinit_menuetc4.cpp
    inline constexpr Function<0x2a0f20, int()> __sinit_m_effect_cpp{}; // __sinit_m_effect.cpp
    inline constexpr Function<0x1dabd80, void()> LoadBaseTexture{}; // LoadBaseTexture__Fv
    inline constexpr Function<0x1dabed0, int(Address loadList, int slot, Address base)> LoadTempTexture{}; // LoadTempTexture__FPPciPc
    inline constexpr Function<0x1dabff0, int(int slot, Address name)> SetTempTexture{}; // SetTempTexture__FiPc
    inline constexpr Function<0x1dac070, void()> MemoryMapDump{}; // MemoryMapDump__Fv
    inline constexpr Function<0x1dac1c0, void()> GameInit{}; // GameInit__Fv
    inline constexpr Function<0x1dad980, int()> GameLoop{}; // GameLoop__Fv
    inline constexpr Function<0x1dadc40, void()> Draw_MainUnitShadow{}; // Draw_MainUnitShadow__Fv
    inline constexpr Function<0x1dade10, void()> Draw_MainUnit{}; // Draw_MainUnit__Fv
    inline constexpr Function<0x1dae2a0, void()> MainDraw_dun{}; // MainDraw__Fv
    inline constexpr Function<0x1db08a0, void()> MoveChara_dun{}; // MoveChara__Fv
    inline constexpr Function<0x1db7450, void()> motionDrive{}; // motionDrive__Fv
    inline constexpr Function<0x1db8790, void()> BtCleatRandomMap{}; // BtCleatRandomMap__Fv
    inline constexpr Function<0x1db91c0, void()> BtCleatFreeMap{}; // BtCleatFreeMap__Fv
    inline constexpr Function<0x1db92e0, void()> BtArrengeMonstor{}; // BtArrengeMonstor__Fv
    inline constexpr Function<0x1db9330, void(int reload)> BtLoadMonstor{}; // BtLoadMonstor__Fi
    inline constexpr Function<0x1db9590, void(Address character2, int redraw)> EquipReAttach{}; // EquipReAttach__FP10CCharacteri
    inline constexpr Function<0x1db9660, void(Address dunPlayerChara, int chara2, int dunWeaponFlag)> EquipWeaponFrame{}; // EquipWeaponFrame__FP10CCharacterii
    inline constexpr Function<0x1db9840, void(Address pack, Address pack2, Address pack3, int pathPrefixe, int reload)> LoadWeapon2{}; // LoadWeapon2__FPUiPUiPUiii
    inline constexpr Function<0x1db9b30, void(Float rate, int bonus)> SwordDmgCheck1{}; // SwordDmgCheck1__Ffi
    inline constexpr Function<0x1db9e00, void()> SetWeaponColor{}; // SetWeaponColor__Fv
    inline constexpr Function<0x1dba060, Pointer<BtShotEffect>(int weaponSlot, int element)> Get_Main_EffectPtr{}; // Get_Main_EffectPtr__Fii
    inline constexpr Function<0x1dba230, void(Address effect, Address pack, int reload)> MainChara_Effect{}; // MainChara_Effect__FP14BT_SHOT_EFFECTPUii
    inline constexpr Function<0x1dba3c0, void(int chara2, int keep, Address pack, Address weapon, Address size, Address size2)> LoadChara2{}; // LoadChara2__FiiPUiPUiPUiPUi
    inline constexpr Function<0x1dba930, void()> LoadData_dun{}; // LoadData__Fv
    inline constexpr Function<0x1dbafd0, int()> BtCheckDamageProc{}; // BtCheckDamageProc__Fv
    inline constexpr Function<0x1dbbee0, void()> BattleActionThlow{}; // BattleActionThlow__Fv
    inline constexpr Function<0x1dbc600, void()> BattleActionDrink{}; // BattleActionDrink__Fv
    inline constexpr Function<0x1dbc8a0, void()> BattleActionOn_Jinn{}; // BattleActionOn_Jinn__Fv
    inline constexpr Function<0x1dbc930, void(Address c, int cframe)> BattleActionPlay_Jinn{}; // BattleActionPlay_Jinn__FP10CCharacteri
    inline constexpr Function<0x1dbcf00, void()> BattleActionOn_Ruby{}; // BattleActionOn_Ruby__Fv
    inline constexpr Function<0x1dbcf80, void(Address character2, int charged, Float rate, int homing)> BattleActionShotRuby{}; // BattleActionShotRuby__FP10CCharacterifi
    inline constexpr Function<0x1dbd350, void(Address character2, int stopped)> BattleActionPlay_Ruby{}; // BattleActionPlay_Ruby__FP10CCharacteri
    inline constexpr Function<0x1dbdb40, void()> BattleActionOn_Ozumond{}; // BattleActionOn_Ozumond__Fv
    inline constexpr Function<0x1dbdbd0, void()> BattleActionOn_Ozumond_H{}; // BattleActionOn_Ozumond_H__Fv
    inline constexpr Function<0x1dbdc70, void()> BattleActionOn_Ozumond_F{}; // BattleActionOn_Ozumond_F__Fv
    inline constexpr Function<0x1dbdcf0, void(int still)> BattleActionPlay_Ozumond{}; // BattleActionPlay_Ozumond__Fi
    inline constexpr Function<0x1dbe0c0, void(int aimed)> BattleActionPlay_Ozumond_H{}; // BattleActionPlay_Ozumond_H__Fi
    inline constexpr Function<0x1dbe3a0, void(int aimed)> BattleActionPlay_Ozumond_F{}; // BattleActionPlay_Ozumond_F__Fi
    inline constexpr Function<0x1dbe760, void(Address cameraFollow, Address polys, Address target, Float minDist, Float maxDist)> CameraAutoMove_dun{}; // CameraAutoMove__FP13CCameraFollowP6CCPolyPfff
    inline constexpr Function<0x1dbe970, void()> autoCamTrial{}; // autoCamTrial__Fv
    inline constexpr Function<0x1dbf9d0, void(int slotModel)> DelActiveItem{}; // DelActiveItem__Fi
    inline constexpr Function<0x1dbfa70, int(Address trapCircle2)> Run_TrapCircle{}; // Run_TrapCircle__FP15MAP_TRAP_CIRCLE
    inline constexpr Function<0x1dbfce0, void()> LockOffTargte{}; // LockOffTargte__Fv
    inline constexpr Function<0x1dbfd10, void()> DrawTargetLife{}; // DrawTargetLife__Fv
    inline constexpr Function<0x1dbfed0, void(Address pos, Float x, Float y, Float size)> DrawtargetCursor{}; // DrawtargetCursor__FPffff
    inline constexpr Function<0x1dc0160, int(int dunCursorTarget, int keepCurrent)> SetNearLockOnTarget{}; // SetNearLockOnTarget__Fii
    inline constexpr Function<0x1dc07a0, void(int dunTarget)> setTargetCursor{}; // setTargetCursor__Fi
    inline constexpr Function<0x1dc0e80, void(Address vector)> unitBlowActionRot{}; // unitBlowActionRot__FPf
    inline constexpr Function<0x1dc0f20, Float(int start)> setUnitDamageColor{}; // setUnitDamageColor__Fi
    inline constexpr Function<0x1dc0ff0, void()> RsetUnitAmbientAnime{}; // RsetUnitAmbientAnime__Fv
    inline constexpr Function<0x1dc1000, void(Float period, Float count2, Float r, Float g, Float b)> setUnitAmbientAnime{}; // setUnitAmbientAnime__Ffffff
    inline constexpr Function<0x1dc1050, void(Address colour)> unitAmbientAnime{}; // unitAmbientAnime__FPf
    inline constexpr Function<0x1dc1180, void(int dunNumber)> LoadStartLogo{}; // LoadStartLogo__Fi
    inline constexpr Function<0x1dc1290, void()> FloorTitleOn{}; // FloorTitleOn__Fv
    inline constexpr Function<0x1dc12c0, void(int on)> SetMIniMapStatus{}; // SetMIniMapStatus__Fi
    inline constexpr Function<0x1dc1300, void()> ResetStatusInfo{}; // ResetStatusInfo__Fv
    inline constexpr Function<0x1dc1400, void()> ResetMovePower{}; // ResetMovePower__Fv
    inline constexpr Function<0x1dc1420, void()> LoaderInit{}; // LoaderInit__Fv
    inline constexpr Function<0x1dc1510, int()> LoaderLoop{}; // LoaderLoop__Fv
    inline constexpr Function<0x1dc1790, void()> InitEyeCamera_dun{}; // InitEyeCamera__Fv
    inline constexpr Function<0x1dc17e0, void()> EyeCamera_dun{}; // EyeCamera__Fv
    inline constexpr Function<0x1dc3580, Pointer<CDataAlloc2>()> __sinit_gameloop_cpp{}; // __sinit_gameloop.cpp
    inline constexpr Function<0x1dabd80, int(Address self, Address file)> CScript_Load{}; // Load__7CScriptFPCc
    inline constexpr Function<0x1dabee0, void(Address self)> CScript_Step{}; // Step__7CScriptFv
    inline constexpr Function<0x1dac110, int(Address self, Address text, int textPos, Address scriptCommand, int command)> CScript_CheckScript{}; // CheckScript__7CScriptFPciP15CSCRIPT_COMMANDi
    inline constexpr Function<0x1dacc50, int(Address self, Address text, int textPos, Address scriptCommand)> CScript_CheckArg{}; // CheckArg__7CScriptFPciP15CSCRIPT_COMMAND
    inline constexpr Function<0x1dad090, int(Address self, Address text, int skipSpace2)> CScript_SkipSpace{}; // SkipSpace__7CScriptFPci
    inline constexpr Function<0x1dad1e0, void(Address self, Float speed2, int white)> CDispFade_FadeOutStart{}; // FadeOutStart__9CDispFadeFfi
    inline constexpr Function<0x1dad200, void(Address self, Float speed2, int white)> CDispFade_FadeInStart{}; // FadeInStart__9CDispFadeFfi
    inline constexpr Function<0x1dad220, void(Address self, Float rate)> CDispFade_FadeInit{}; // FadeInit__9CDispFadeFf
    inline constexpr Function<0x1dad240, Float(Address self)> CDispFade_GetRate{}; // GetRate__9CDispFadeFv
    inline constexpr Function<0x1dad250, void(Address self, Address packet)> CDispFade_FadeOut{}; // FadeOut__9CDispFadeFP13sceVif1Packet
    inline constexpr Function<0x1dad430, void(Address self, Address packet)> CDispFade_FadeIn{}; // FadeIn__9CDispFadeFP13sceVif1Packet
    inline constexpr Function<0x1dad610, void(Address self, Address camera2, int drawSmoke)> CBombEffect_Draw{}; // Draw__11CBombEffectFP7CCamerai
    inline constexpr Function<0x1dad9c0, void(Address self)> CBombEffect_Step{}; // Step__11CBombEffectFv
    inline constexpr Function<0x1dadd50, void(Address self, Address camera2)> CMajinBeem_Draw{}; // Draw__10CMajinBeemFP7CCamera
    inline constexpr Function<0x1dadfa0, void(Address self, Address camera2, Address glowPos, Address move)> CMajinBeem_Draw2{}; // Draw2__10CMajinBeemFP7CCameraPfPf
    inline constexpr Function<0x1dae340, void(Address self)> CMajinBeem_Step{}; // Step__10CMajinBeemFv
    inline constexpr Function<0x1dae590, void(Address self, Address place, Float alpha, int level)> CSeireiKing_Draw{}; // Draw__11CSeireiKingFPffi
    inline constexpr Function<0x1daedb0, void(Address self, Address camera2, Address lightPos, Address move)> CSeireiKing_Draw2{}; // Draw2__11CSeireiKingFP7CCameraPfPf
    inline constexpr Function<0x1daf130, void(Address self)> CSeireiKing_Step{}; // Step__11CSeireiKingFv
    inline constexpr Function<0x1daf1c0, void()> OpeningInit{}; // OpeningInit__Fv
    inline constexpr Function<0x1daf4c0, void()> LoadMessage{}; // LoadMessage__Fv
    inline constexpr Function<0x1daf6c0, void()> LoadScene{}; // LoadScene__Fv
    inline constexpr Function<0x1daf7e0, void()> LoadSceneBG{}; // LoadSceneBG__Fv
    inline constexpr Function<0x1daf970, int()> OpeningLoop{}; // OpeningLoop__Fv
    inline constexpr Function<0x1dafaa0, void()> SceneChange{}; // SceneChange__Fv
    inline constexpr Function<0x1dafc50, void()> PauseProcess{}; // PauseProcess__Fv
    inline constexpr Function<0x1dafed0, void()> SoundStop{}; // SoundStop__Fv
    inline constexpr Function<0x1daff10, void()> WaitKeyProcess{}; // WaitKeyProcess__Fv
    inline constexpr Function<0x1db0090, void()> MotionProcess{}; // MotionProcess__Fv
    inline constexpr Function<0x1db0450, void()> SoundProcess{}; // SoundProcess__Fv
    inline constexpr Function<0x1db0780, void()> DrawProcess{}; // DrawProcess__Fv
    inline constexpr Function<0x1db0ae0, void()> DrawMess{}; // DrawMess__Fv
    inline constexpr Function<0x1db0eb0, void()> OpBgmPlay{}; // OpBgmPlay__Fv
    inline constexpr Function<0x1db0f40, int(Address soundPos, Float x, Float soundFar, int portNo, int program, int note)> OpPlayVolPanSE{}; // OpPlayVolPanSE__FPfffiii
    inline constexpr Function<0x1db10a0, void(Address soundPos, Float x, Float soundFar, int portNo, int program, int note)> OpSetVolPanSE{}; // OpSetVolPanSE__FPfffiii
    inline constexpr Function<0x1db1210, void(int portNo, int program, int note, Float volumeRate)> OpPlayVolSE{}; // OpPlayVolSE__Fiiif
    inline constexpr Function<0x1db12f0, int(int portNo)> OpGetVolSQ{}; // OpGetVolSQ__Fi
    inline constexpr Function<0x1db1360, void()> FadeCansel{}; // FadeCansel__Fv
    inline constexpr Function<0x1db1400, void(Address file)> OPAnalyz{}; // OPAnalyz__FPc
    inline constexpr Function<0x1db2930, void()> OPMdsLoad{}; // OPMdsLoad__Fv
    inline constexpr Function<0x1db4830, int(Address script, int checkArg_title2)> skipSpace_title{}; // skipSpace__FPci
    inline constexpr Function<0x1db4940, int(Address script, int scriptPos, Address teigiTag)> checkArg_title{}; // checkArg__FPciPi
    inline constexpr Function<0x1db4ec0, void()> OpA_InitProcess{}; // OpA_InitProcess__Fv
    inline constexpr Function<0x1db5070, void()> LoadTexture_title{}; // LoadTexture__Fv
    inline constexpr Function<0x1db5420, void()> LoadData_title{}; // LoadData__Fv
    inline constexpr Function<0x1db5750, void()> SetDanceMotion{}; // SetDanceMotion__Fv
    inline constexpr Function<0x1db58a0, int()> InitDancerPos{}; // InitDancerPos__Fv
    inline constexpr Function<0x1db59d0, void()> OpA_DrawProcess{}; // OpA_DrawProcess__Fv
    inline constexpr Function<0x1db6710, void()> DrawCloud{}; // DrawCloud__Fv
    inline constexpr Function<0x1db6940, void()> SmokeProcess{}; // SmokeProcess__Fv
    inline constexpr Function<0x1db6bf0, void()> OpA_MotionProcess{}; // OpA_MotionProcess__Fv
    inline constexpr Function<0x1db75d0, void()> MoveDancers{}; // MoveDancers__Fv
    inline constexpr Function<0x1db7760, void()> ReaderShadow{}; // ReaderShadow__Fv
    inline constexpr Function<0x1db7820, void()> DancerShadow{}; // DancerShadow__Fv
    inline constexpr Function<0x1db78e0, void()> ShogunShadow{}; // ShogunShadow__Fv
    inline constexpr Function<0x1db79b0, void()> ShisaiShadow{}; // ShisaiShadow__Fv
    inline constexpr Function<0x1db7a80, void(Float x, Float height, Float z)> DrawShadow{}; // DrawShadow__Ffff
    inline constexpr Function<0x1db7b90, void()> OpA_SoundProcess{}; // OpA_SoundProcess__Fv
    inline constexpr Function<0x1db82d0, void()> setTexScroll{}; // setTexScroll__Fv
    inline constexpr Function<0x1db8550, void()> setCloudTexScroll{}; // setCloudTexScroll__Fv
    inline constexpr Function<0x1db87d0, void(int actor)> FaceChange{}; // FaceChange__Fi
    inline constexpr Function<0x1db8f00, void(int loadPack, int actor)> LoadCharaData{}; // LoadCharaData__Fii
    inline constexpr Function<0x1db90e0, void()> LoadMotionData{}; // LoadMotionData__Fv
    inline constexpr Function<0x1db93d0, void()> OpB_LoadDataBG{}; // OpB_LoadDataBG__Fv
    inline constexpr Function<0x1db9420, void()> OpB_LoadDataBG2{}; // OpB_LoadDataBG2__Fv
    inline constexpr Function<0x1db9470, void()> OpB_InitProcess{}; // OpB_InitProcess__Fv
    inline constexpr Function<0x1dba1c0, void()> OpB_InitProcess2{}; // OpB_InitProcess2__Fv
    inline constexpr Function<0x1dba8c0, void()> OpB_MotionProcess{}; // OpB_MotionProcess__Fv
    inline constexpr Function<0x1dbad20, void()> OpB_SoundProcess{}; // OpB_SoundProcess__Fv
    inline constexpr Function<0x1dbb220, void()> OpB_DrawProcess{}; // OpB_DrawProcess__Fv
    inline constexpr Function<0x1dbb8a0, void()> setTexAnime{}; // setTexAnime__Fv
    inline constexpr Function<0x1dbba90, void(int actor)> FaceChange_title{}; // FaceChange__Fi
    inline constexpr Function<0x1dbbea0, void()> OpC_LoadDataBG{}; // OpC_LoadDataBG__Fv
    inline constexpr Function<0x1dbbef0, void()> OpC_LoadDataBG2{}; // OpC_LoadDataBG2__Fv
    inline constexpr Function<0x1dbbf40, void()> OpC_LoadDataBG3{}; // OpC_LoadDataBG3__Fv
    inline constexpr Function<0x1dbbf90, void()> OpC_LoadDataBG4{}; // OpC_LoadDataBG4__Fv
    inline constexpr Function<0x1dbbfe0, void()> OpC_LoadDataBG5{}; // OpC_LoadDataBG5__Fv
    inline constexpr Function<0x1dbc030, void()> OpC_InitProcess{}; // OpC_InitProcess__Fv
    inline constexpr Function<0x1dbcdd0, void()> OpC_InitProcess2{}; // OpC_InitProcess2__Fv
    inline constexpr Function<0x1dbd2e0, void()> OpC_InitProcess3{}; // OpC_InitProcess3__Fv
    inline constexpr Function<0x1dbda20, void()> OpC_InitProcess4{}; // OpC_InitProcess4__Fv
    inline constexpr Function<0x1dbdcf0, void()> OpC_InitProcess5{}; // OpC_InitProcess5__Fv
    inline constexpr Function<0x1dbe5a0, void()> MapLoad{}; // MapLoad__Fv
    inline constexpr Function<0x1dbec60, void()> MapLoad2{}; // MapLoad2__Fv
    inline constexpr Function<0x1dbf300, void()> OpC_MotionProcess{}; // OpC_MotionProcess__Fv
    inline constexpr Function<0x1dbfb10, void()> LoadCharaMajin{}; // LoadCharaMajin__Fv
    inline constexpr Function<0x1dbfc20, void()> OpC_SoundProcess{}; // OpC_SoundProcess__Fv
    inline constexpr Function<0x1dc0550, void()> OpC_DrawProcess{}; // OpC_DrawProcess__Fv
    inline constexpr Function<0x1dc1a00, void()> DrawDancer{}; // DrawDancer__Fv
    inline constexpr Function<0x1dc1ee0, void()> InchikiShadow{}; // InchikiShadow__Fv
    inline constexpr Function<0x1dc2360, void(int shadowNo, Float x, Float matrix, Float z)> DrawShadow_title{}; // DrawShadow__Fifff
    inline constexpr Function<0x1dc24a0, void()> MajinBeemProcess{}; // MajinBeemProcess__Fv
    inline constexpr Function<0x1dc2d30, void()> SmokeProcess_title{}; // SmokeProcess__Fv
    inline constexpr Function<0x1dc32a0, void()> WaterProcess{}; // WaterProcess__Fv
    inline constexpr Function<0x1dc3480, int(int actor)> KageCheck{}; // KageCheck__Fi
    inline constexpr Function<0x1dc35b0, void(Float x, Float y, Float z, int keepAmbient)> LightSet{}; // LightSet__Ffffi
    inline constexpr Function<0x1dc3880, void()> setTexScroll_title{}; // setTexScroll__Fv
    inline constexpr Function<0x1dc3ad0, void()> setTexAnim_title{}; // setTexAnim__Fv
    inline constexpr Function<0x1dc3c90, void(int actor)> FaceChange3{}; // FaceChange__Fi
    inline constexpr Function<0x1dc40b0, void()> OpD_LoadDataBG{}; // OpD_LoadDataBG__Fv
    inline constexpr Function<0x1dc4100, void()> OpD_LoadDataBG2{}; // OpD_LoadDataBG2__Fv
    inline constexpr Function<0x1dc4180, void()> OpD_InitProcess{}; // OpD_InitProcess__Fv
    inline constexpr Function<0x1dc48e0, void()> OpD_InitProcess2{}; // OpD_InitProcess2__Fv
    inline constexpr Function<0x1dc4f30, void(Address frameVu1)> SkyColor{}; // SkyColor__FP9CFrameVu1
    inline constexpr Function<0x1dc50d0, void()> OpD_MotionProcess{}; // OpD_MotionProcess__Fv
    inline constexpr Function<0x1dc5600, void()> OpD_SoundProcess{}; // OpD_SoundProcess__Fv
    inline constexpr Function<0x1dc5b60, void()> OpD_DrawProcess{}; // OpD_DrawProcess__Fv
    inline constexpr Function<0x1dc6540, void()> EffectAtraPrizum{}; // EffectAtraPrizum__Fv
    inline constexpr Function<0x1dc68f0, void(Address at2)> RollLight{}; // RollLight__FPf
    inline constexpr Function<0x1dc6c70, void(Float alpha)> EffectSeireiKing{}; // EffectSeireiKing__Ff
    inline constexpr Function<0x1dc6d90, void()> LensFreaProcess{}; // LensFreaProcess__Fv
    inline constexpr Function<0x1dc6e70, void()> Setsumei{}; // Setsumei__Fv
    inline constexpr Function<0x1dc8600, void()> HamonProcess{}; // HamonProcess__Fv
    inline constexpr Function<0x1dc8930, void(int actor)> FaceChange4{}; // FaceChange__Fi
    inline constexpr Function<0x1dc8c50, void()> RushInit{}; // RushInit__Fv
    inline constexpr Function<0x1dc8eb0, int()> RushLoop{}; // RushLoop__Fv
    inline constexpr Function<0x1dc90a0, void()> MotionProcess_title{}; // MotionProcess__Fv
    inline constexpr Function<0x1dc9e70, void()> DrawProcess_title{}; // DrawProcess__Fv
    inline constexpr Function<0x1dca1c0, void()> SoundProcess_title{}; // SoundProcess__Fv
    inline constexpr Function<0x1dcaec0, void(Address animeSeq, Address frames, Address vector, Address vector2)> SetObjAnime{}; // SetObjAnime__FPcP9CFrameVu1PfPf
    inline constexpr Function<0x1dcb020, void()> WaterProcess_title{}; // WaterProcess__Fv
    inline constexpr Function<0x1dcb2b0, void()> DataLoad{}; // DataLoad__Fv
    inline constexpr Function<0x1dcb560, void()> InitProcA{}; // InitProcA__Fv
    inline constexpr Function<0x1dcbd90, void()> DrawProcA{}; // DrawProcA__Fv
    inline constexpr Function<0x1dcc570, void()> InitProcB{}; // InitProcB__Fv
    inline constexpr Function<0x1dccd20, void()> DrawProcB{}; // DrawProcB__Fv
    inline constexpr Function<0x1dcd1d0, void()> AtraLight{}; // AtraLight__Fv
    inline constexpr Function<0x1dcd460, void()> InitProcC{}; // InitProcC__Fv
    inline constexpr Function<0x1dcdae0, void()> DrawProcC{}; // DrawProcC__Fv
    inline constexpr Function<0x1dcde60, void()> InitProcD{}; // InitProcD__Fv
    inline constexpr Function<0x1dce480, int()> DrawProcD{}; // DrawProcD__Fv
    inline constexpr Function<0x1dce6a0, void()> InitProcE{}; // InitProcE__Fv
    inline constexpr Function<0x1dcebe0, void()> DrawProcE{}; // DrawProcE__Fv
    inline constexpr Function<0x1dcee10, void()> InitProcF{}; // InitProcF__Fv
    inline constexpr Function<0x1dcf4a0, int()> DrawProcF{}; // DrawProcF__Fv
    inline constexpr Function<0x1dcf720, void()> InitProcG{}; // InitProcG__Fv
    inline constexpr Function<0x1dcfcf0, int()> DrawProcG{}; // DrawProcG__Fv
    inline constexpr Function<0x1dcfef0, void()> InitProcH{}; // InitProcH__Fv
    inline constexpr Function<0x1dd08e0, void()> DrawProcH{}; // DrawProcH__Fv
    inline constexpr Function<0x1dd0ca0, void()> InitProcI{}; // InitProcI__Fv
    inline constexpr Function<0x1dd14c0, int()> DrawProcI{}; // DrawProcI__Fv
    inline constexpr Function<0x1dd1760, void()> InitProcTitle{}; // InitProcTitle__Fv
    inline constexpr Function<0x1dd1800, void()> DrawProcTitle{}; // DrawProcTitle__Fv
    inline constexpr Function<0x1dd1ab0, void(int returning)> TitleInit{}; // TitleInit__Fi
    inline constexpr Function<0x1dd2220, int()> TitleLoop{}; // TitleLoop__Fv
    inline constexpr Function<0x1dd2c10, void()> TitleDraw{}; // TitleDraw__Fv
    inline constexpr Function<0x1dd3e00, void(Address self)> CLogo_construct{}; // __ct__5CLogoFv
    inline constexpr Function<0x1dd3e40, void(Address self)> CLogo_Init{}; // Init__5CLogoFv
    inline constexpr Function<0x1dd3f00, void(Address self)> CLogo_Fade{}; // Fade__5CLogoFv
    inline constexpr Function<0x1dd3f80, void(Address self)> CLogo_FadeOut{}; // FadeOut__5CLogoFv
    inline constexpr Function<0x1dd3fc0, void(Address self, Float motionFrame)> CLogo_Sparkdraw{}; // Sparkdraw__5CLogoFf
    inline constexpr Function<0x1dd4290, void(Address self)> CLogo_Draw{}; // Draw__5CLogoFv
    inline constexpr Function<0x1dd43d0, void(Address self)> CLogo_Move{}; // Move__5CLogoFv
    inline constexpr Function<0x1dd4420, void(Address self)> CSprite_construct{}; // __ct__7CSpriteFv
    inline constexpr Function<0x1dd4470, void(Address self)> CSprite_Init{}; // Init__7CSpriteFv
    inline constexpr Function<0x1dd44c0, void(Address self)> CSprite_Move{}; // Move__7CSpriteFv
    inline constexpr Function<0x1dd4760, void(Address self)> CSprite_Draw{}; // Draw__7CSpriteFv
    inline constexpr Function<0x1dd4cb0, int(Address self)> CSprite_Se{}; // Se__7CSpriteFv
    inline constexpr Function<0x1dd4cc0, void(Address self)> CCursol_construct{}; // __ct__7CCursolFv
    inline constexpr Function<0x1dd4cf0, void(Address self)> CCursol_Init{}; // Init__7CCursolFv
    inline constexpr Function<0x1dd4d20, int(Address self)> CCursol_Move{}; // Move__7CCursolFv
    inline constexpr Function<0x1dd50b0, void(Address self, Float targetY)> CCursol_Set{}; // Set__7CCursolFf
    inline constexpr Function<0x1dd50c0, int(Address self)> CCursol_GetSelect{}; // GetSelect__7CCursolFv
    inline constexpr Function<0x1dd50d0, int(Address self)> CCursol_GetPos{}; // GetPos__7CCursolFv
    inline constexpr Function<0x1dd5100, int(Address self)> CScFader_In{}; // In__8CScFaderFv
    inline constexpr Function<0x1dd5150, int(Address self)> CScFader_In2{}; // In2__8CScFaderFv
    inline constexpr Function<0x1dd51a0, int(Address self)> CScFader_Out{}; // Out__8CScFaderFv
    inline constexpr Function<0x1dd51f0, int(Address self, int max)> CScFader_Get{}; // Get__8CScFaderFi
    inline constexpr Function<0x1dd5230, void(Address self)> CScFader_Skip{}; // Skip__8CScFaderFv
    inline constexpr Function<0x1dd5240, void(int portNo, int program, int note, Float volumeRate)> TiPlayVolSE{}; // TiPlayVolSE__Fiiif
    inline constexpr Function<0x1de0f80, Pointer<ClsMes>()> __sinit_opening_cpp{}; // __sinit_opening.cpp
    inline constexpr Function<0x1de10d0, int()> __sinit_op_a_cpp{}; // __sinit_op_a.cpp
    inline constexpr Function<0x1de1300, Pointer<CMapObject>()> __sinit_op_b_cpp{}; // __sinit_op_b.cpp
    inline constexpr Function<0x1de14b0, int()> __sinit_op_c_cpp{}; // __sinit_op_c.cpp
    inline constexpr Function<0x1de15c0, int()> __sinit_op_d_cpp{}; // __sinit_op_d.cpp
    inline constexpr Function<0x1de1720, Pointer<CRunEffect>()> __sinit_rushmovi_cpp{}; // __sinit_rushmovi.cpp
    inline constexpr Function<0x1de1860, void()> __sinit_title_cpp{}; // __sinit_title.cpp
}
namespace dc::game
{
    using namespace functions;

    inline Double operator+(Double a, Double b) { return dpadd(a, b); }
    inline Double operator-(Double a, Double b) { return dpsub(a, b); }
    inline Double operator*(Double a, Double b) { return dpmul(a, b); }
    inline Double operator/(Double a, Double b) { return dpdiv(a, b); }
    inline bool operator==(Double a, Double b) { return game_dpfeq(a, b); }
    inline bool operator!=(Double a, Double b) { return game_dpfne(a, b); }
    inline bool operator<(Double a, Double b) { return game_dpflt(a, b); }
    inline bool operator<=(Double a, Double b) { return game_dpfle(a, b); }
    inline bool operator>(Double a, Double b) { return game_dpfgt(a, b); }
    inline bool operator>=(Double a, Double b) { return game_dpfge(a, b); }
}

namespace dc::decomp
{
    inline Double::Double(Float f) : Double(dc::game::functions::fptodp(f)) {}
    inline Double::Double(int i) : Double(dc::game::functions::litodp(i)) {}
    inline Double::operator Float() const { return dc::game::functions::dptofp(*this); }
    inline Double::operator int() const { return dc::game::functions::dptoli(*this); }
}
