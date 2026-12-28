module;
#include <meta>
export module semantic_link_query_scope;

namespace objects {
namespace {
int x = 0;
}
} // namespace objects
static_assert(std::meta::has_linkage(^^objects::x));
static_assert(!std::meta::has_module_linkage(^^objects::x));
static_assert(std::meta::has_internal_linkage(^^objects::x));
static_assert(!std::meta::has_external_linkage(^^objects::x));

namespace methods {
namespace {
struct X {
  int x();
};
} // namespace
} // namespace methods
static_assert(std::meta::has_linkage(^^methods::X::x));
static_assert(!std::meta::has_module_linkage(^^methods::X::x));
static_assert(std::meta::has_internal_linkage(^^methods::X::x));
static_assert(!std::meta::has_external_linkage(^^methods::X::x));

namespace templates {
namespace {
template<class T> struct x {};
} // namespace
} // namespace templates
static_assert(std::meta::has_linkage(^^templates::x));
static_assert(!std::meta::has_module_linkage(^^templates::x));
static_assert(std::meta::has_internal_linkage(^^templates::x));
static_assert(!std::meta::has_external_linkage(^^templates::x));

namespace named {
namespace x {}
} // namespace named
static_assert(std::meta::has_linkage(^^named::x));
static_assert(!std::meta::has_module_linkage(^^named::x));
static_assert(!std::meta::has_internal_linkage(^^named::x));
static_assert(std::meta::has_external_linkage(^^named::x));

namespace aliases {
namespace body {}
namespace x = body;
} // namespace aliases
static_assert(!std::meta::has_linkage(^^aliases::x));
static_assert(!std::meta::has_module_linkage(^^aliases::x));
static_assert(!std::meta::has_internal_linkage(^^aliases::x));
static_assert(!std::meta::has_external_linkage(^^aliases::x));

namespace enums {
namespace {
enum class x { A };
}
} // namespace enums
static_assert(std::meta::has_linkage(^^enums::x));
static_assert(!std::meta::has_module_linkage(^^enums::x));
static_assert(std::meta::has_internal_linkage(^^enums::x));
static_assert(!std::meta::has_external_linkage(^^enums::x));

export inline int answer() { return 42; }
