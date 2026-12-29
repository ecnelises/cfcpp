#pragma once
#include "base/base.hpp"
#include <optional>

namespace cf::front {
// Canonical text has lowercase hexadecimal digits and four separators.
std::optional<string> windows_uuid(string_view text);
} // namespace cf::front
