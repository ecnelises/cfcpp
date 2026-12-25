module;
#include "tools/files.hpp"
#include "tools/process.hpp"
#include "tools/services.hpp"

export module cfcpp.tools:fs;
export import cfcpp.base;

export namespace cf {
using ::cf::DiskProject;
using ::cf::read_file;
using ::cf::spawn;
using ::cf::SystemServices;
using ::cf::write_file;
} // namespace cf
