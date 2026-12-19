#pragma once
class Offsets {
public:
  static inline uintptr_t Il2Cpp = 0x0;
  static inline uintptr_t UnityCpp = 0x0;

  static inline uintptr_t InitBase = 0xA342EFC;

  static inline uintptr_t StaticClass = 0x5C;
  static inline uintptr_t CurrentMatch = 0x50;
  static inline uintptr_t CurrentMatchGame = 0x4;
  static inline uintptr_t MatchStatus = 0x8C;
  static inline uintptr_t LocalPlayer = 0x94;
  static inline uintptr_t DictionaryEntities = 0x68;
  static inline uintptr_t GameTimer = 0x10;
  static inline uintptr_t FixedDeltaTime = 0x24;

  static inline uintptr_t Player_IsDead = 0x50;
  static inline uintptr_t Player_Name = 0x31C;
  static inline uintptr_t Player_Data = 0x48;
  static inline uintptr_t IsClientBot = 0x324;
  static inline uintptr_t TeamModeID = 0x294;
  static inline uintptr_t Player_ShadowBase = 0x1A60;
  static inline uintptr_t XPose = 0x78;
  static inline uintptr_t PlayerID = 0x268;

  // ===== PROFILE INFO (rank/level) =====
  static inline uintptr_t ProfProfile = 0x1A74;
  static inline uintptr_t ProfAccountID = 0x8;
  static inline uintptr_t ProfRegion = 0x10;
  static inline uintptr_t ProfLevel = 0x14;
  static inline uintptr_t ProfRank = 0x58;
  static inline uintptr_t ProfRankPoint = 0x5C;
  static inline uintptr_t ProfCSRank = 0x64;
  static inline uintptr_t ProfCSRankPoint = 0x68;
  static inline uintptr_t ProfPeakRankPos = 0x60;
  static inline uintptr_t ProfCSPeakRankPos = 0x6C;

  // ===== LOCAL PLAYER KILL COUNT =====
  static inline uintptr_t UIModelMatch = 0x248;          // GameFacade.m_UIModelMatch
  static inline uintptr_t LocalPlayerKillCount = 0x21C;  // UIModelMatch.m_LocalPlayerKillCount

  // ===== UI COLOR (crosshair / ammo / stats) =====
  static inline uintptr_t BaseGame_UIScene = 0x8;             // BaseGame.m_UIScene
  static inline uintptr_t Scene_HudWeaponInfoCtrl = 0x35C;    // UIInGameScene.m_HudWeaponInfoController
  static inline uintptr_t Scene_CrossHairCtrl = 0x3D0;        // UIInGameScene.m_CrossHairCtrl
  static inline uintptr_t Scene_PlayerStatsCtrl = 0x4E8;      // UIInGameScene.m_PlayerStatsCtrl
  static inline uintptr_t Ctrl_View = 0x5C;                   // UIHudCrosshairsController.m_View / UIHudPlayerStatsController.m_View
  static inline uintptr_t Cross_SpriteGunSightCenter = 0xA0;  // UIHudCrosshairsView.SpriteGunSightCenter
  static inline uintptr_t Cross_SightCenterLight = 0xA4;               // UIHudCrosshairsView.SightCenterLight
  static inline uintptr_t Cross_SpriteHealingGunSightCenter = 0xA8;    // UIHudCrosshairsView.SpriteHealingGunSightCenter
  static inline uintptr_t Cross_HealingGunSightCenterLight = 0xAC;     // UIHudCrosshairsView.HealingGunSightCenterLight
  static inline uintptr_t Stats_HPBar = 0x58;                 // UIHudPlayerStatsView.HPBar
  static inline uintptr_t UISprite_Color = 0x94;              // UIWidget.mColor
  static inline uintptr_t WeaponInfo_AmmoColorHigh = 0x38;    // UIHudWeaponInfoController.AmmoColorHigh
  static inline uintptr_t WeaponInfo_AmmoColorMid = 0x48;     // UIHudWeaponInfoController.AmmoColorMid
  static inline uintptr_t WeaponInfo_AmmoColorLow = 0x58;     // UIHudWeaponInfoController.AmmoColorLow

  // crosshair original colors (static readonly Color em UIHudCrosshairsController)
  // bloco continuo de 0x0 a 0x100 (stride 0x10): AIM_/CHARGE_/GUNSIGHTCENTER_/RELOAD_
  static inline uintptr_t Sync_CrossStatic_Start = 0x0;                        // AIM_COLOR_NO_TARGET
  static inline uintptr_t Sync_CrossStatic_End = 0x100;                        // CHANGE_RELOAD_SPEED_FAIL
  static inline uintptr_t Cross_GunSightCenterColorNoTarget = 0x90;          // UIHudCrosshairsController.GUNSIGHTCENTER_COLOR_NO_TARGET
  static inline uintptr_t Cross_GunSightCenterColorHasTarget = 0xA0;         // UIHudCrosshairsController.GUNSIGHTCENTER_COLOR_HAS_TARGET
  static inline uintptr_t Cross_GunSightCenterColorThermalHasTarget = 0xB0;  // UIHudCrosshairsController.GUNSIGHTCENTER_COLOR_THERMAL_HAS_TARGET
  static inline uintptr_t Cross_TechGunSightCenterColor = 0xD0;              // UIHudCrosshairsController.TECH_GUNSIGHTCENTER_COLOR

  // ===== DAMAGE COLOR (UIHudNameDamageController) =====
  static inline uintptr_t Scene_EnemyNames = 0x16C;           // UIInGameScene.m_EnemyNames
  static inline uintptr_t Dict_Entries = 0xC;                 // Dictionary._entries
  static inline uintptr_t Dict_Count = 0x10;                  // Dictionary._count
  static inline uintptr_t Dmg_ColorSlots_Start = 0x5C;        // UIHudNameDamageController.CRITICAL_DAMAGE
  static inline uintptr_t Dmg_ColorSlots_End = 0xDC;          // UIHudNameDamageController.HEADSHOT_DAMAGE
  static inline uintptr_t Dmg_AccumulatedDamageInfo = 0xF4;   // UIHudNameDamageController.m_AccumulatedDamageInfo
  static inline uintptr_t Dmg_Info_DamageIconColor = 0x2C;    // AccumulatedDamageInfo.DamageIconColor

  static inline uintptr_t AvatarManager = 0x504;
  static inline uintptr_t Avatar = 0xA8;
  static inline uintptr_t Avatar_IsVisible = 0x95;
  static inline uintptr_t Avatar_Data = 0x14;
  static inline uintptr_t Avatar_Data_IsTeam = 0x59;

  static inline uintptr_t MainCameraTransform = 0x28C;
  static inline uintptr_t FollowCamera = 0x494;
  static inline uintptr_t Camera_IntPtr = 0x8;

  static inline uintptr_t LockedAimingCollider = 0x54;
  static inline uintptr_t Collider = 0x4E8;
  static inline uintptr_t AimbotVisible = Collider;
  static inline uintptr_t Camera = 0x18;
  static inline uintptr_t AimRotation = 0x12C4;      // Player.m_CurrentAimRotation
  static inline uintptr_t AimRotationPrev = 0x12B4;  // Player prev aim quaternion
  static inline uintptr_t AimRotationBackup = 0x12D4;// Player backup aim quaternion
  static inline uintptr_t m_SwapWeaponTime = 0x570;  // Player.CallSetAimRotationCount
  static inline uintptr_t FollowCamera_m_RightOffset = 0x64;
  static inline uintptr_t FollowCamera_m_UpOffset = 0x68;
  static inline uintptr_t FollowCamera_m_VisionSpeed = 0x48;

  static inline uintptr_t CurrentObserver = 0xB4;
  static inline uintptr_t ObserverPlayer = 0x28;

  static inline uintptr_t Weapon = 0x434;
  static inline uintptr_t WeaponData = 0x58;
  static inline uintptr_t Weapon_ItemId = 0x494;
  static inline uintptr_t WeaponSkinMap = 0x18D8;
  static inline uintptr_t WeaponRecoil = 0xC;
  static inline uintptr_t UnkPlayerWeaponInfoClass = 0x4A8;
  static inline uintptr_t IsCombineWeapon = 0xD8;
  static inline uintptr_t WeaponOnHand = 0x54;
  static inline uintptr_t CombineWeaponOnHand = 0x58;
  static inline uintptr_t Weapon_Info = 0x64;
  static inline uintptr_t WeaponID = 0x10;
  static inline uintptr_t Weapon_FireDelay = 0x10;
  static inline uintptr_t Weapon_IsSighting = 0x5CC;

  static inline uintptr_t sAim1 = 0x58C;
  static inline uintptr_t sAim2 = 0x9D0;
  static inline uintptr_t sAim3 = 0x38;
  static inline uintptr_t sAim4 = 0x2C;

  static inline uintptr_t LocalPlayerIsFiring = sAim1;
  static inline uintptr_t LastAimingInfoFromWeapon = sAim2;
  static inline uintptr_t WeaponInfo = sAim2;
  static inline uintptr_t GunTipPosition = sAim3;
  static inline uintptr_t BulletHit = sAim4;
  static inline uintptr_t SilentLegitIsFiring = sAim1;
  static inline uintptr_t SilentLegitWeaponInfo = sAim2;
  static inline uintptr_t SilentLegitGunTip = sAim3;
  static inline uintptr_t SilentLegitBulletHit = sAim4;

  static inline uintptr_t ViewMatrix = 0xE8;

  static inline uintptr_t Weapon_FireComponent = 0x58;
  static inline uintptr_t Weapon_ChangeWeaponTime = 0x44;
  static inline uintptr_t Weapon_ChangeWeaponAnimSpeed = 0x48;
  static inline uintptr_t Weapon_LastFireTickCount = 0x444;
  static inline uintptr_t Weapon_LastFiringTime = 0x43C;
  static inline uintptr_t Weapon_LastPullBoltTime = 0x440;
  static inline uintptr_t Weapon_NotReadyTimeFromPreWeapon = 0x44;
  static inline uintptr_t Weapon_LastStartFireReqTickCount = 0x448;
  static inline uintptr_t Weapon_LastSwapSuccessTime = 0x3E8;

  static inline uintptr_t WeaponFireComponent_FireInterval = 0x120;

  static inline uintptr_t LocalPlayerAttributes = 0x500;
  static inline uintptr_t PlayerAttributes = 0x500;
  static inline uintptr_t NoReload = 0xC1;
  static inline uintptr_t UnlimitedAmmo = 0xE0;
  static inline uintptr_t RapidfirePtr = 0x1C8;
  static inline uintptr_t FireInterval = RapidfirePtr;
  static inline uintptr_t FireIntervalScaleTwo = RapidfirePtr;
  static inline uintptr_t FallingSpeedUpScale = 0x1D4;
  static inline uintptr_t RunSpeedUpScale = 0x1D8;
  static inline uintptr_t WalkDownSpeedScale = 0x1DC;

  static inline uintptr_t Player_SecondaryWeapon = 0x3F8;
  static inline uintptr_t Player_WeaponFireComponent = 0x8FC;

  static inline uintptr_t LevelObjectManager = 0x60;
  static inline uintptr_t LevelObjectManagerAlt = 0x64;
  static inline uintptr_t LootTransformComponent = 0x3C;
  static inline uintptr_t LootPickupList = 0xDC;
  static inline uintptr_t LootPickupListAlt = 0xC4;

  static inline uintptr_t InSnowSlideWayDashing = 0x15E8;

  static inline uintptr_t isBotOffs = 0x1B0;
  static inline uintptr_t HeadCollider = 0x360;
  static inline uintptr_t ReplaceCollider = LockedAimingCollider;
  static inline uintptr_t SilentFiring = 0x6C0;
  static inline uintptr_t SilentHit = 0x7D0;
  static inline uintptr_t Silents = sAim3;
  static inline uintptr_t Silentr = sAim4;

  static inline uintptr_t BaseProfileInfo = ProfProfile;
  static inline uintptr_t isFiring = LocalPlayerIsFiring;
  static inline uintptr_t StartPosition = GunTipPosition;
  static inline uintptr_t RayDir = BulletHit;
  static inline uintptr_t WeaponInfoOnWeapon = Weapon_Info;
  static inline uintptr_t ShadowState = Player_ShadowBase;
  static inline uintptr_t m_PlayerID = PlayerID;
  static inline uintptr_t LevelUp = ProfProfile;
  static inline uintptr_t Player_IsFemale = 0x7D8;

  // ===== MISC (mantidos do projeto) =====
  static inline uintptr_t Vida = 0x10;
  static inline uintptr_t Pool_Health = 0x10;
  static inline uintptr_t NoRecoilFlag = 0x548;
  static inline uintptr_t FireComponent = 0x58;

  // ===== SPEED TIMER =====
  static inline uintptr_t GameFacadeTimer = 0x10;
  static inline uintptr_t TimerFixedDeltaTime = 0x24;

  // ===== NO GRAVITY FLY =====
  static inline uintptr_t MovementComponent = 0x139C;
  static inline uintptr_t Position = 0x20;
  static inline uintptr_t VSpeed = 0x2C;
  static inline uintptr_t IsGrounded = 0x13F0;

  // ===== VISION HACK =====
  static inline uintptr_t FollowCameraFOVOffset = 0x48;

  // ===== SEMI TELA PARADA (UserControlHandler) =====
  static inline uintptr_t UserControl = 0x344;
  static inline uintptr_t AxisData = 0x34;
  static inline uintptr_t FingerInDashArea = 0x4C;
  static inline uintptr_t IsTouched = 0x37;
  static inline uintptr_t LockFingerInDashArea = 0x50;
  static inline uintptr_t DashByMovingJoystick = 0x58;

  // ===== BACK JUMP (GameVarDef) =====
  static inline uintptr_t EnableAccelerationOnFalling = 0x27CA;
  static inline uintptr_t EnableLowFallingSwapWeapon = 0x2AE5;

  // ===== COMPAT (mantidos para exploits existentes) =====
  static inline uintptr_t BrutalSilentWeaponInfo = sAim2;
  static inline uintptr_t BrutalSilentGunTipPosition = sAim3;
  static inline uintptr_t BrutalSilentBulletHit = sAim4;
  static inline uintptr_t WeaponDataFoda = Weapon_Info;
  static inline uintptr_t PlayerAttributesFoda = PlayerAttributes;
  static inline uintptr_t NoReloadFoda = NoReload;
  static inline uintptr_t ColliderHECFNHJKOMN = Collider;
  static inline uintptr_t ColliderINICDNFOFJB = LockedAimingCollider;
  static inline uintptr_t IsFiring = LocalPlayerIsFiring;
  static inline uintptr_t NoReload2 = NoReload;
  static inline uintptr_t RightcameraOffset = sAim3;
  static inline uintptr_t Phase1CameraEulerAnglesY = 0x48;

  // ===== AIM RAGE (EliteXzp AimbotPullThreadFunc) =====
  static inline uintptr_t isfemale = Player_IsFemale;                   // 0x7D8
  static inline uintptr_t MainCamTransform = MainCameraTransform;       // 0x28C
  static inline uintptr_t PlayerNetwork_HHCBNAPCKHF = Player_ShadowBase; // 0x1A60 (m_ShadowState)
  static inline uintptr_t ShadowState_TargetPos = 0x28;
  static inline uintptr_t ShadowState_StartRot = 0x34;
  static inline uintptr_t ShadowState_TargetRot = 0x44;

  class Bones {
  public:
    static inline uintptr_t Head = 0x49C;
    static inline uintptr_t Root = 0x4B0;
    static inline uintptr_t RootBone = 0x4B0;
    static inline uintptr_t Hip = 0x4A0;
    static inline uintptr_t Spine = 0x4A4;
    static inline uintptr_t Neck = 0x4A4;
    static inline uintptr_t Groin = 0x4AC;
    static inline uintptr_t LeftAnkle = 0x4B8;
    static inline uintptr_t RightAnkle = 0x4BC;
    static inline uintptr_t LeftCalf = 0x4B4;
    static inline uintptr_t RightCalf = 0x4B0;
    static inline uintptr_t LeftFoot = 0x4C0;
    static inline uintptr_t RightFoot = 0x4C4;
    static inline uintptr_t LeftShoulder = 0x4D0;
    static inline uintptr_t RightShoulder = 0x4D4;
    static inline uintptr_t LeftHand = 0x4C4;
    static inline uintptr_t RightHand = 0x498;
    static inline uintptr_t LeftElbow = 0x4E4;
    static inline uintptr_t RightElbow = 0x4E0;
    static inline uintptr_t LeftWrist = 0x4DC;
    static inline uintptr_t RightWrist = 0x4D8;
    static inline uintptr_t LeftWristJoint = 0x4DC;
    static inline uintptr_t RightWristJoint = 0x4D8;

    // Aliases adicionais
    static inline uintptr_t Pelvis = Hip;
    static inline uintptr_t HipCenter = Hip;
  };
};