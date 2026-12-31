module;
#include "base/base.hpp"
#include "base/json.hpp"
#include "base/utf8.hpp"

export module cfcpp.base:core;

export namespace cf {
using ::cf::align_up;
using ::cf::Dialect;
using ::cf::Error;
using ::cf::fail;
using ::cf::failure;
using ::cf::hex_bytes;
using ::cf::Json;
using ::cf::Loc;
using ::cf::quote;
using ::cf::read_utf8;
using ::cf::require_input;
using ::cf::Result;
using ::cf::SourceName;
using ::cf::Target;
using ::cf::targets;
using ::cf::unhex;
using ::cf::utf8;
using ::cf::valid_utf8;
} // namespace cf
