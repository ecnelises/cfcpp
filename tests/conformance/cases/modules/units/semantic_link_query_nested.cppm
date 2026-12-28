module;
#include <meta>
export module semantic_link_query_nested;

namespace classes {
struct X {
  struct x {};
};
} // namespace classes
static_assert(std::meta::has_linkage(^^classes::X::x));
static_assert(std::meta::has_module_linkage(^^classes::X::x));
static_assert(!std::meta::has_internal_linkage(^^classes::X::x));
static_assert(!std::meta::has_external_linkage(^^classes::X::x));

namespace exported_classes {
export struct X {
  struct x {};
};
} // namespace exported_classes
static_assert(std::meta::has_linkage(^^exported_classes::X::x));
static_assert(!std::meta::has_module_linkage(^^exported_classes::X::x));
static_assert(!std::meta::has_internal_linkage(^^exported_classes::X::x));
static_assert(std::meta::has_external_linkage(^^exported_classes::X::x));

namespace enums {
struct X {
  enum class x { A };
};
} // namespace enums
static_assert(std::meta::has_linkage(^^enums::X::x));
static_assert(std::meta::has_module_linkage(^^enums::X::x));
static_assert(!std::meta::has_internal_linkage(^^enums::X::x));
static_assert(!std::meta::has_external_linkage(^^enums::X::x));

namespace exported_enums {
export struct X {
  enum class x { A };
};
} // namespace exported_enums
static_assert(std::meta::has_linkage(^^exported_enums::X::x));
static_assert(!std::meta::has_module_linkage(^^exported_enums::X::x));
static_assert(!std::meta::has_internal_linkage(^^exported_enums::X::x));
static_assert(std::meta::has_external_linkage(^^exported_enums::X::x));

namespace nested {
struct X {
  struct Y {
    enum class x { A };
  };
};
} // namespace nested
static_assert(std::meta::has_linkage(^^nested::X::Y::x));
static_assert(std::meta::has_module_linkage(^^nested::X::Y::x));
static_assert(!std::meta::has_internal_linkage(^^nested::X::Y::x));
static_assert(!std::meta::has_external_linkage(^^nested::X::Y::x));

export inline int answer() { return 42; }
