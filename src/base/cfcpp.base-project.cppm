module;
#include "base/project.hpp"
#include "base/proposals.hpp"
#include "base/services.hpp"

export module cfcpp.base:project;

export namespace cf {
namespace fs = ::cf::fs;
using ::cf::GuestServices;
using ::cf::MemoryProject;
using ::cf::Project;
} // namespace cf

export namespace cf::experimental {
using ::cf::experimental::Proposal;
using ::cf::experimental::resolve;
} // namespace cf::experimental
