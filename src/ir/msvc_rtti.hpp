#pragma once

namespace cf::ir::msvc {
// Microsoft x64 runtime symbols shared by COFF lowering and IR replay.
inline constexpr char type_info_table[] = "??_7type_info@@6B@";
inline constexpr char type_info_delete[] = "??_Gtype_info@@UEAAPEAXI@Z";
} // namespace cf::ir::msvc
