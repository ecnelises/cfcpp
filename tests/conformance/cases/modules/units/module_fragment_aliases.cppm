module;
#include "module_fragment_aliases.hpp"
export module module_fragment_aliases;
using namespace other;
namespace ext {
namespace nested {}
} // namespace ext
namespace n = ::ext::nested;
export namespace api {
using n::get;
using n::Number;
} // namespace api
