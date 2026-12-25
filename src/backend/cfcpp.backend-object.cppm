module;
#include "backend/backend.hpp"

export module cfcpp.backend:object;
export import cfcpp.base;
export import cfcpp.ir;

export namespace cf::backend {
using ::cf::backend::Bytes;
using ::cf::backend::coff;
using ::cf::backend::elf;
using ::cf::backend::Image;
using ::cf::backend::macho;
using ::cf::backend::macos_major;
using ::cf::backend::Reference;
using ::cf::backend::Reloc;
using ::cf::backend::Section;
using ::cf::backend::Segment;
using ::cf::backend::Symbol;
} // namespace cf::backend
