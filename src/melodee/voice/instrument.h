// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Paul Weigl
#pragma once
#include "melodee/model/project.h"
#include <filesystem>
namespace melodee {
inline bool verbal_entry(const Project& project, unsigned entry) {
    if (entry >= max_plugins) return false;
    auto stem = std::filesystem::path(project.plugins[entry].path).stem().string();
    return stem == "VerbalInstrument" || stem == "VerbalSample";
}
inline bool verbal_track(const Project& project, const Track& track) {
    return track.engine == EngineKind::Plugin && verbal_entry(project, track.plugin);
}
}
