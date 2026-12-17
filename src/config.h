#pragma once

inline bool windowed = true;
inline constexpr int fontSize = 32;

inline constexpr int ticksPerSecond = 128;
inline constexpr double tickLength = 1.0 / ticksPerSecond;
inline constexpr double maxCatchUpSeconds = 0.25;
inline constexpr int maxTicksPerFrame = static_cast<int>(maxCatchUpSeconds * ticksPerSecond);