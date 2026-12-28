module;
#include <meta>
export module semantic_link_query_object;

namespace objects {
int x;
}
static_assert(std::meta::has_linkage(^^objects::x));
static_assert(std::meta::has_module_linkage(^^objects::x));
static_assert(!std::meta::has_internal_linkage(^^objects::x));
static_assert(!std::meta::has_external_linkage(^^objects::x));

namespace exported_objects {
export int x;
}
static_assert(std::meta::has_linkage(^^exported_objects::x));
static_assert(!std::meta::has_module_linkage(^^exported_objects::x));
static_assert(!std::meta::has_internal_linkage(^^exported_objects::x));
static_assert(std::meta::has_external_linkage(^^exported_objects::x));

namespace tls {
thread_local int x;
}
static_assert(std::meta::has_linkage(^^tls::x));
static_assert(std::meta::has_module_linkage(^^tls::x));
static_assert(!std::meta::has_internal_linkage(^^tls::x));
static_assert(!std::meta::has_external_linkage(^^tls::x));

namespace exported_tls {
export thread_local int x;
}
static_assert(std::meta::has_linkage(^^exported_tls::x));
static_assert(!std::meta::has_module_linkage(^^exported_tls::x));
static_assert(!std::meta::has_internal_linkage(^^exported_tls::x));
static_assert(std::meta::has_external_linkage(^^exported_tls::x));

namespace local_objects {
static int x;
}
static_assert(std::meta::has_linkage(^^local_objects::x));
static_assert(!std::meta::has_module_linkage(^^local_objects::x));
static_assert(std::meta::has_internal_linkage(^^local_objects::x));
static_assert(!std::meta::has_external_linkage(^^local_objects::x));

export inline int answer() { return 42; }
