#pragma once

inline int window_sum(int left, int right) { return left + right; }

inline int clamp_to(int value, int limit) { return value > limit ? limit : value; }
