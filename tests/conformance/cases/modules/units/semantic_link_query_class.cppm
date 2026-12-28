module;
#include <meta>
export module semantic_link_query_class;

namespace hidden {
template<class T> struct x {
  T t;
};
} // namespace hidden
static_assert(std::meta::has_linkage(^^hidden::x));
static_assert(std::meta::has_module_linkage(^^hidden::x));
static_assert(!std::meta::has_internal_linkage(^^hidden::x));
static_assert(!std::meta::has_external_linkage(^^hidden::x));

namespace visible {
export template<class T> struct x {
  T t;
};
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

namespace explicit_hidden {
template<class T> struct x {
  T t;
};
template<> struct x<int> {
  int y;
};
} // namespace explicit_hidden
static_assert(std::meta::has_linkage(^^explicit_hidden::x<int>));
static_assert(std::meta::has_module_linkage(^^explicit_hidden::x<int>));
static_assert(!std::meta::has_internal_linkage(^^explicit_hidden::x<int>));
static_assert(!std::meta::has_external_linkage(^^explicit_hidden::x<int>));

namespace explicit_visible {
export template<class T> struct x {};
template<> struct x<int> {};
} // namespace explicit_visible
static_assert(std::meta::has_linkage(^^explicit_visible::x<int>));
static_assert(!std::meta::has_module_linkage(^^explicit_visible::x<int>));
static_assert(!std::meta::has_internal_linkage(^^explicit_visible::x<int>));
static_assert(std::meta::has_external_linkage(^^explicit_visible::x<int>));

export inline int answer() { return 42; }
