module;
#include <meta>
export module semantic_link_query_call;

namespace hidden {
template<class T> int x(T a) { return 42; }
} // namespace hidden
static_assert(std::meta::has_linkage(^^hidden::x));
static_assert(std::meta::has_module_linkage(^^hidden::x));
static_assert(!std::meta::has_internal_linkage(^^hidden::x));
static_assert(!std::meta::has_external_linkage(^^hidden::x));

namespace visible {
export template<class T> int x(T a) { return 42; }
} // namespace visible
static_assert(std::meta::has_linkage(^^visible::x));
static_assert(!std::meta::has_module_linkage(^^visible::x));
static_assert(!std::meta::has_internal_linkage(^^visible::x));
static_assert(std::meta::has_external_linkage(^^visible::x));
static_assert(std::meta::has_linkage(^^hidden::x<int>));
static_assert(std::meta::has_module_linkage(^^hidden::x<int>));
static_assert(!std::meta::has_internal_linkage(^^hidden::x<int>));
static_assert(!std::meta::has_external_linkage(^^hidden::x<int>));
static_assert(std::meta::has_linkage(^^visible::x<int>));
static_assert(!std::meta::has_module_linkage(^^visible::x<int>));
static_assert(!std::meta::has_internal_linkage(^^visible::x<int>));
static_assert(std::meta::has_external_linkage(^^visible::x<int>));

namespace internal {
template<class T> static int x(T a) { return a; }
} // namespace internal
static_assert(std::meta::has_linkage(^^internal::x));
static_assert(!std::meta::has_module_linkage(^^internal::x));
static_assert(std::meta::has_internal_linkage(^^internal::x));
static_assert(!std::meta::has_external_linkage(^^internal::x));
static_assert(std::meta::has_linkage(^^internal::x<int>));
static_assert(!std::meta::has_module_linkage(^^internal::x<int>));
static_assert(std::meta::has_internal_linkage(^^internal::x<int>));
static_assert(!std::meta::has_external_linkage(^^internal::x<int>));

export inline int answer() { return 42; }
