#pragma once
#include "base/base.hpp"

namespace cf {
// The original x64 Windows profile had a single spelling in persisted
// images. Accept that spelling only at the artifact boundary. In particular,
// do not extend module or ODR compatibility to arbitrary command-line aliases.
inline string image_target_name(const Json &image) {
  const auto &name = image.at("target").str();
  if (name == "x86_64-windows")
    return Target{Target::X64, Target::Windows}.name();
  return name;
}
} // namespace cf
