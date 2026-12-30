module;
#include "module_fragment_nested.hpp"
export module module_fragment_nested;
export namespace api {
namespace inner {
inline int now() { return object; }
} // namespace inner
} // namespace api
