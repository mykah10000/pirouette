#pragma once

#include <unordered_map>
#include <raylib.h>
#include <functional>
#include "player.h"
#include "map.h"

inline bool windowed = true;
inline constexpr int fontSize = 32;

inline constexpr int ticksPerSecond = 128;
inline constexpr double tickLength = 1.0 / ticksPerSecond;
inline constexpr double maxCatchUpSeconds = 0.25;
inline constexpr int maxTicksPerFrame = static_cast<int>(maxCatchUpSeconds * ticksPerSecond);

//inputs
inline const std::unordered_map<int, std::function<void(Player&, const Map&)>> actions = {
    {KEY_W, &Player::moveForward },
    {KEY_S, &Player::moveBackward },
    {KEY_A, &Player::moveLeft },
    {KEY_D, &Player::moveRight },
};