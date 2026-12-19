#pragma once
#include <cstdint>
#include <string>
// Offsets Principales

std::string GamePackage;
uintptr_t Il2Cpp;
uintptr_t Libunity;
uintptr_t WallHackLocation;
uintptr_t NightLocation;
uintptr_t InitBase;
uintptr_t StaticClass;
uintptr_t DictionaryEntities;
uintptr_t WukongOrion;
uintptr_t ViewMatrix;


uintptr_t MatchStatus;
uintptr_t CurrentMatch;


uintptr_t LocalPlayer;
uintptr_t Player_IsDead;
uintptr_t Player_Name;
uintptr_t Player_Data;
uintptr_t Player_ShadowBase;
uintptr_t AvatarManager;
uintptr_t Avatar;
uintptr_t Avatar_IsVisible;
uintptr_t Avatar_Data;
uintptr_t Avatar_Data_IsTeam;
uintptr_t HealdShieldEP;
uintptr_t XPose;


uintptr_t FollowCamera;
uintptr_t Camera;
uintptr_t AimRotation;
uintptr_t MainCameraTransform;


uintptr_t Weapon;
uintptr_t WeaponData;
uintptr_t WeaponRecoil;

uintptr_t LocalPlayerAttributes;
uintptr_t NoReloadOffset;
uintptr_t MedikitOffset;
uintptr_t Speed;
uintptr_t RageCollider;
uintptr_t isFiringOffset;
uintptr_t BaseProfileInfo;
uintptr_t PlayerIDOffset;
uintptr_t AmmoOffs;
uintptr_t FasFireOffs;
uintptr_t OffsQuickSwitch;
uintptr_t AimSilent1;
uintptr_t AimSilent2;
uintptr_t AimSilent3;
uintptr_t AimSilent4;


uintptr_t Head;


uintptr_t Spine;
uintptr_t Root;
uintptr_t Hip;


uintptr_t LeftSholder;
uintptr_t LeftElbow;
uintptr_t LeftWrist;
uintptr_t LeftHand;


uintptr_t RightSholder;
uintptr_t RightElbow;
uintptr_t RightWrist;
uintptr_t RightHand;

uintptr_t FireInterval;
uintptr_t LeftCalf;
uintptr_t LeftFoot;

uintptr_t RepeatFireInterval;
uintptr_t RightCalf;
uintptr_t RightFoot;
uintptr_t Weapon_AddFireSpeed;
uintptr_t PA_FireIntervalScaleBuffECA;

// Inicializar offsets según el juego
void initOffsets(int game)
{
    if (game == 0) {
        // FF Normal
        GamePackage = "com.dts.freefireth";

        Il2Cpp = 0x0;
        Libunity = 0x0;
        InitBase = 0xA150120;
        StaticClass = 0x5C;
        FireInterval = 0x100;
        Weapon_AddFireSpeed = 0x4A4;
        WukongOrion = 0xB7C;
        RepeatFireInterval = 0x128;
        PA_FireIntervalScaleBuffECA = 0x1D0;
        //WallHackLocation = 0x152570E;
        //NightLocation = 0x2F89FF;

        CurrentMatch = 0x50;
        MatchStatus = 0x8C;

        LocalPlayer = 0x94;
        DictionaryEntities = 0x6C;

        Player_IsDead = 0x50;
        Player_Name = 0x35C;
        Player_Data = 0x48;
        RageCollider = 0x4E8;

        Player_ShadowBase = 0x1DB8;
        XPose = 0x78;

        AvatarManager = 0x544;
        Avatar = 0xA8;
        Avatar_IsVisible = 0x99;
        Avatar_Data = 0x14;
        Avatar_Data_IsTeam = 0x59;

        FollowCamera = 0x4D4;
        Camera = 0x18;
        AimRotation = 0x480;
        MainCameraTransform = 0x2C8;

        Weapon = 0x474;
        WeaponData = 0x58;
        WeaponRecoil = 0x0C;

        ViewMatrix = 0xE0;
        LocalPlayerAttributes = 0x53C;
        Speed = 0x3BC;
        AmmoOffs = 0x4CC;
        isFiringOffset = 0x5CC;
        BaseProfileInfo = 0x1DCC;
        HealdShieldEP = 0x10;
        NoReloadOffset = 0xC1;
        AimSilent1 = 0x5CC;
        AimSilent2 = 0xA50;
        AimSilent3 = 0x38;
        AimSilent4 = 0x2C;

        // Offsets de Huesos (OB56)
        Head = 0x4DC;            // Cabeza

        // === Torso / Core ===
        Spine = 0x4E4;           // Columna / Neck
        Root = 0x4F0;            // Raíz
        Hip = 0x4E0;             // Cadera

        // === Brazo Izquierdo ===
        LeftSholder = 0x510;     // Hombro Izquierdo
        LeftElbow = 0x524;       // Codo Izquierdo
        LeftWrist = 0x51C;       // Muñeca Izquierda
        LeftHand = 0x508;        // Mano Izquierda

        // === Brazo Derecho ===
        RightSholder = 0x514;    // Hombro Derecho
        RightElbow = 0x520;      // Codo Derecho
        RightWrist = 0x518;      // Muñeca Derecha
        RightHand = 0x4D8;       // Mano Derecha

        // === Pierna Izquierda ===
        LeftCalf = 0x4F8;        // Pantorrilla / Tobillo Izquierdo
        LeftFoot = 0x500;        // Pie Izquierdo

        // === Pierna Derecha ===
        RightCalf = 0x4FC;       // Pantorrilla / Tobillo Derecho
        RightFoot = 0x504;       // Pie Derecho
    }

}
