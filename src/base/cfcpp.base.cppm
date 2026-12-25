module;
#include "base/base.hpp"
#include "base/json.hpp"
#include "base/lifetime.hpp"
#include "base/observe.hpp"
#include "base/project.hpp"
#include "base/proposals.hpp"
#include "base/services.hpp"

export module cfcpp.base;

export namespace cf {
namespace fs = ::cf::fs;
using ::cf::align_up;
using ::cf::CancelCheck;
using ::cf::Cancelled;
using ::cf::Dialect;
using ::cf::Error;
using ::cf::EventLog;
using ::cf::ExceptionAction;
using ::cf::fail;
using ::cf::failure;
using ::cf::GuestServices;
using ::cf::hex_bytes;
using ::cf::Json;
using ::cf::LifetimeTrace;
using ::cf::Loc;
using ::cf::MemoryProject;
using ::cf::OverloadTrace;
using ::cf::poll;
using ::cf::Project;
using ::cf::quote;
using ::cf::require_input;
using ::cf::Result;
using ::cf::SemanticTrace;
using ::cf::SourceMap;
using ::cf::SpecializationTrace;
using ::cf::Target;
using ::cf::targets;
using ::cf::unhex;
using ::cf::utf8;
} // namespace cf

export namespace cf::experimental {
using ::cf::experimental::Proposal;
using ::cf::experimental::resolve;
} // namespace cf::experimental
