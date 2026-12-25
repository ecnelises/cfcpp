module;
#include "front/parser.hpp"

export module cfcpp.front:parser;
export import cfcpp.base;
export import :ast;
export import :odr;

export namespace cf::front {
using ::cf::front::Parser;
} // namespace cf::front
