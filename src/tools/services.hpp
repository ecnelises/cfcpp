#pragma once
#include "base/services.hpp"

namespace cf {
class SystemServices final : public GuestServices {
public:
  int64_t cpu_ticks() const override;
  std::optional<Time> clock(Clock kind, bool resolution) const override;
  bool entropy(std::span<char> bytes) const override;
  std::optional<std::string> current_zone() const override;
  bool local_time(int64_t seconds, Calendar &out) const override;
  std::optional<int64_t> make_time(Calendar &inout) const override;
};
} // namespace cf
