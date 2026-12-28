module;
#include <meta>
export module semantic_link_query_pattern;

namespace methods {
template<class T> struct X {
  int x(int a) { return a; }
};
} // namespace methods
static_assert(std::meta::has_linkage(^^methods::X<int>::x));
static_assert(std::meta::has_module_linkage(^^methods::X<int>::x));
static_assert(!std::meta::has_internal_linkage(^^methods::X<int>::x));
static_assert(!std::meta::has_external_linkage(^^methods::X<int>::x));

namespace exported_methods {
export template<class T> struct X {
  int x(int a) { return a; }
};
} // namespace exported_methods
static_assert(std::meta::has_linkage(^^exported_methods::X<int>::x));
static_assert(!std::meta::has_module_linkage(^^exported_methods::X<int>::x));
static_assert(!std::meta::has_internal_linkage(^^exported_methods::X<int>::x));
static_assert(std::meta::has_external_linkage(^^exported_methods::X<int>::x));

namespace method_templates {
struct X {
  template<class T> int x(T a) { return a; }
};
} // namespace method_templates
static_assert(std::meta::has_linkage(^^method_templates::X::x));
static_assert(std::meta::has_module_linkage(^^method_templates::X::x));
static_assert(!std::meta::has_internal_linkage(^^method_templates::X::x));
static_assert(!std::meta::has_external_linkage(^^method_templates::X::x));

namespace exported_templates {
export struct X {
  template<class T> int x(T a) { return a; }
};
} // namespace exported_templates
static_assert(std::meta::has_linkage(^^exported_templates::X::x));
static_assert(!std::meta::has_module_linkage(^^exported_templates::X::x));
static_assert(!std::meta::has_internal_linkage(^^exported_templates::X::x));
static_assert(std::meta::has_external_linkage(^^exported_templates::X::x));

export inline int answer() { return 42; }
