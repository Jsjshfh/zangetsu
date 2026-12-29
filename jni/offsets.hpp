#pragma once
#include <cstdint>

namespace Zangetsu {
namespace Offsets {

    // ===== cxw (Player) =====
    constexpr uintptr_t Player_CmdByte      = 0x90;   // поле <reew> (byte) — команда/состояние
    constexpr uintptr_t Player_Ydk           = 0x70;   // ydk: HP/броня/патроны (ushort'ы)
    constexpr uintptr_t Player_Fvn           = 0x78;   // fvn -> cnc (позиция/состояние)
    constexpr uintptr_t Player_Xdz           = 0x88;   // xdz (визуал/границы)
    constexpr uintptr_t Player_Persp         = 0x80;   // syr (First/ThirdPerson)

    // ===== cxw methods (RVA из dump.cs 1.2.0) =====
    constexpr uintptr_t RVA_GetPosition      = 0xA12BC54; // wxad() -> Vector3
    constexpr uintptr_t RVA_GetRotation      = 0xA12FF08; // kwts() -> Quaternion
    constexpr uintptr_t RVA_IsAlive          = 0xA13C35C; // kopm() -> bool
    constexpr uintptr_t RVA_GetTeamByte      = 0xA138CD4; // oqsl() -> byte (команда)

    // ===== qzl (state) =====
    constexpr uintptr_t Qzl_HealthFloat      = 0x10;   // <xbqh> (float) — HP-кандидат
    constexpr uintptr_t Qzl_FlagBool         = 0x1C;   // <aovk> (bool)  — жив-кандидат

    // ===== ydk (HP/ammo block) =====
    constexpr uintptr_t Ydk_Field1           = 0x10;   // ushort
    constexpr uintptr_t Ydk_Field2           = 0x12;   // ushort
    constexpr uintptr_t Ydk_Field3           = 0x14;   // ushort
    constexpr uintptr_t Ydk_Field4           = 0x16;   // ushort
    constexpr uintptr_t Ydk_Field5           = 0x18;   // ushort
    constexpr uintptr_t Ydk_Field6           = 0x1A;   // ushort
    constexpr uintptr_t Ydk_Bool             = 0x1C;   // bool
    constexpr uintptr_t Ydk_Float            = 0x20;   // float

    // ===== Camera =====
    constexpr uintptr_t RVA_WorldToScreen    = 0x73658AC; // Camera.WorldToScreenPoint(Vector3)
    constexpr uintptr_t RVA_WorldToCamMat    = 0x734B32C; // get_worldToCameraMatrix()
    constexpr uintptr_t RVA_ProjectionMat    = 0x734CD0C; // get_projectionMatrix()

    // ===== TeamSide =====
    constexpr int Team_T                     = 1;
    constexpr int Team_Ct                    = 2;

    // ===== XRView (offset viewMatrix внутри) =====
    constexpr uintptr_t XRView_ViewMatrix    = 0x40;

} // namespace Offsets
} // namespace Zangetsu
