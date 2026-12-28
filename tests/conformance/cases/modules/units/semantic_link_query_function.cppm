module;
#include <meta>
export module semantic_link_query_function;

namespace hidden {
int x(int a) { return a; }
} // namespace hidden
static_assert(std::meta::has_linkage(^^hidden::x));
static_assert(std::meta::has_module_linkage(^^hidden::x));
static_assert(!std::meta::has_internal_linkage(^^hidden::x));
static_assert(!std::meta::has_external_linkage(^^hidden::x));

namespace visible {
export int x(int a) { return a; }
} // namespace visible
static_assert(std::meta::has_linkage(^^visible::x));
static_assert(!std::meta::has_module_linkage(^^visible::x));
static_assert(!std::meta::has_internal_linkage(^^visible::x));
static_assert(std::meta::has_external_linkage(^^visible::x));

namespace internal {
static int x(int a) { return a; }
} // namespace internal
static_assert(std::meta::has_linkage(^^internal::x));
static_assert(!std::meta::has_module_linkage(^^internal::x));
static_assert(std::meta::has_internal_linkage(^^internal::x));
static_assert(!std::meta::has_external_linkage(^^internal::x));

namespace c_linkage {
extern "C" int x(int);
}
static_assert(std::meta::has_linkage(^^c_linkage::x));
static_assert(!std::meta::has_module_linkage(^^c_linkage::x));
static_assert(!std::meta::has_internal_linkage(^^c_linkage::x));
static_assert(std::meta::has_external_linkage(^^c_linkage::x));

namespace cpp_linkage {
extern "C++" int x(int a) { return a; }
} // namespace cpp_linkage
static_assert(std::meta::has_linkage(^^cpp_linkage::x));
static_assert(!std::meta::has_module_linkage(^^cpp_linkage::x));
static_assert(!std::meta::has_internal_linkage(^^cpp_linkage::x));
static_assert(std::meta::has_external_linkage(^^cpp_linkage::x));

export inline int answer() { return 42; }
