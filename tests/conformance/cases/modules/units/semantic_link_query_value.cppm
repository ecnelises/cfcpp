module;
#include <meta>
export module semantic_link_query_value;

namespace hidden {
template<class T> inline int x = 42;
}
static_assert(std::meta::has_linkage(^^hidden::x));
static_assert(std::meta::has_module_linkage(^^hidden::x));
static_assert(!std::meta::has_internal_linkage(^^hidden::x));
static_assert(!std::meta::has_external_linkage(^^hidden::x));

namespace visible {
export template<class T> inline int x = 42;
}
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

namespace global_templates {
extern "C++" {
template<class T> inline int x = 42;
}
} // namespace global_templates
static_assert(std::meta::has_linkage(^^global_templates::x<int>));
static_assert(!std::meta::has_module_linkage(^^global_templates::x<int>));
static_assert(!std::meta::has_internal_linkage(^^global_templates::x<int>));
static_assert(std::meta::has_external_linkage(^^global_templates::x<int>));

namespace internal {
template<class T> static int x = 42;
}
static_assert(std::meta::has_linkage(^^internal::x<int>));
static_assert(!std::meta::has_module_linkage(^^internal::x<int>));
static_assert(std::meta::has_internal_linkage(^^internal::x<int>));
static_assert(!std::meta::has_external_linkage(^^internal::x<int>));

export inline int answer() { return 42; }
