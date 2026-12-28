module;
#include <meta>
export module semantic_link_query_generic;

namespace aliases {
template<class T> using x = T *;
}
static_assert(std::meta::has_linkage(^^aliases::x));
static_assert(std::meta::has_module_linkage(^^aliases::x));
static_assert(!std::meta::has_internal_linkage(^^aliases::x));
static_assert(!std::meta::has_external_linkage(^^aliases::x));

namespace exported_aliases {
export template<class T> using x = T *;
}
static_assert(std::meta::has_linkage(^^exported_aliases::x));
static_assert(!std::meta::has_module_linkage(^^exported_aliases::x));
static_assert(!std::meta::has_internal_linkage(^^exported_aliases::x));
static_assert(std::meta::has_external_linkage(^^exported_aliases::x));

namespace concepts {
template<class T>
concept x = sizeof(T) > 0;
}
static_assert(std::meta::has_linkage(^^concepts::x));
static_assert(std::meta::has_module_linkage(^^concepts::x));
static_assert(!std::meta::has_internal_linkage(^^concepts::x));
static_assert(!std::meta::has_external_linkage(^^concepts::x));

namespace exported_concepts {
export template<class T>
concept x = sizeof(T) > 0;
}
static_assert(std::meta::has_linkage(^^exported_concepts::x));
static_assert(!std::meta::has_module_linkage(^^exported_concepts::x));
static_assert(!std::meta::has_internal_linkage(^^exported_concepts::x));
static_assert(std::meta::has_external_linkage(^^exported_concepts::x));

namespace ordinary {
using x = int;
}
static_assert(!std::meta::has_linkage(^^ordinary::x));
static_assert(!std::meta::has_module_linkage(^^ordinary::x));
static_assert(!std::meta::has_internal_linkage(^^ordinary::x));
static_assert(!std::meta::has_external_linkage(^^ordinary::x));

export inline int answer() { return 42; }
