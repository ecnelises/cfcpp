module;
#include <meta>
export module semantic_link_query_record;

namespace classes {
struct x {
  int v;
};
} // namespace classes
static_assert(std::meta::has_linkage(^^classes::x));
static_assert(std::meta::has_module_linkage(^^classes::x));
static_assert(!std::meta::has_internal_linkage(^^classes::x));
static_assert(!std::meta::has_external_linkage(^^classes::x));

namespace exported_classes {
export struct x {
  int v;
};
} // namespace exported_classes
static_assert(std::meta::has_linkage(^^exported_classes::x));
static_assert(!std::meta::has_module_linkage(^^exported_classes::x));
static_assert(!std::meta::has_internal_linkage(^^exported_classes::x));
static_assert(std::meta::has_external_linkage(^^exported_classes::x));

namespace enums {
enum class x { A };
}
static_assert(std::meta::has_linkage(^^enums::x));
static_assert(std::meta::has_module_linkage(^^enums::x));
static_assert(!std::meta::has_internal_linkage(^^enums::x));
static_assert(!std::meta::has_external_linkage(^^enums::x));

namespace exported_enums {
export enum class x { A };
}
static_assert(std::meta::has_linkage(^^exported_enums::x));
static_assert(!std::meta::has_module_linkage(^^exported_enums::x));
static_assert(!std::meta::has_internal_linkage(^^exported_enums::x));
static_assert(std::meta::has_external_linkage(^^exported_enums::x));

namespace global_classes {
extern "C++" {
struct x {};
}
} // namespace global_classes
static_assert(std::meta::has_linkage(^^global_classes::x));
static_assert(!std::meta::has_module_linkage(^^global_classes::x));
static_assert(!std::meta::has_internal_linkage(^^global_classes::x));
static_assert(std::meta::has_external_linkage(^^global_classes::x));

namespace global_enums {
extern "C++" {
enum class x { a };
}
} // namespace global_enums
static_assert(std::meta::has_linkage(^^global_enums::x));
static_assert(!std::meta::has_module_linkage(^^global_enums::x));
static_assert(!std::meta::has_internal_linkage(^^global_enums::x));
static_assert(std::meta::has_external_linkage(^^global_enums::x));

export inline int answer() { return 42; }
