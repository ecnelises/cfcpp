#pragma once
#include "engine/engine.hpp"

namespace cf::wire {
inline constexpr size_t request_bytes = 8u << 20;
inline constexpr size_t result_bytes = 16u << 20;
Json capabilities();
// A single complete envelope, including source rejections and transport errors.
string submit(const Engine &engine, string_view bytes,
              const CancelCheck *cancel = nullptr);
Result<string> replay(const Engine &engine, string_view saved);
} // namespace cf::wire
