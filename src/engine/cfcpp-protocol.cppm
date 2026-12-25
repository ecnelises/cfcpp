module;
#include "engine/protocol.hpp"

export module cfcpp:protocol;
export import cfcpp.base;
export import cfcpp.ir;
export import :engine;

export namespace cf::wire {
using ::cf::wire::capabilities;
using ::cf::wire::replay;
using ::cf::wire::request_bytes;
using ::cf::wire::result_bytes;
using ::cf::wire::submit;
} // namespace cf::wire
