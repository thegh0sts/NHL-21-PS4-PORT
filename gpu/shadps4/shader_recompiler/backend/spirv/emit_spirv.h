// SPDX-FileCopyrightText: Copyright 2024 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <vector>
#include "shader_recompiler/backend/bindings.h"
#include "shader_recompiler/ir/program.h"
#include "shader_recompiler/profile.h"

namespace Shader::Backend::SPIRV {

[[nodiscard]] std::vector<u32> EmitSPIRV(const Profile& profile, const RuntimeInfo& runtime_info,
                                         const IR::Program& program, Bindings& binding);

// bbport: loops leave after 65536 (pixel shaders: 1024) consecutive iterations unless BB_SHADER_LOOP_GUARD=0. The
// pipeline cache keys its SPIR-V on this, so switching it retranslates the cached shaders.
[[nodiscard]] bool LoopGuardEnabled();

/// bbport: the pixel shaders' limit: 128, or BB_PIXEL_LOOP_LIMIT (1024, 512, 256, 128 or 64). `variant`: 0 for
/// 1024, else its place in that list; part of the shader cache's version, so a change rebuilds them.
[[nodiscard]] u32 PixelLoopLimit(u32* variant = nullptr);

} // namespace Shader::Backend::SPIRV
