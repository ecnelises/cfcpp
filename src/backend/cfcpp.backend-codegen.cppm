module;
#include "backend/backend.hpp"
#include "backend/wasm.hpp"

export module cfcpp.backend:codegen;
export import cfcpp.base;
export import cfcpp.ir;
export import :object;

export namespace cf::backend {
using ::cf::backend::generate;
using ::cf::backend::startup;
using ::cf::backend::windows_startup;
using ::cf::backend::wasm;
} // namespace cf::backend
