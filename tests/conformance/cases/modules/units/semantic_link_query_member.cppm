module;
#include <meta>
export module semantic_link_query_member;

namespace methods {
struct X {
  int x() const { return 1; }
};
} // namespace methods
static_assert(std::meta::has_linkage(^^methods::X::x));
static_assert(std::meta::has_module_linkage(^^methods::X::x));
static_assert(!std::meta::has_internal_linkage(^^methods::X::x));
static_assert(!std::meta::has_external_linkage(^^methods::X::x));

namespace exported_methods {
export struct X {
  int x() const { return 1; }
};
} // namespace exported_methods
static_assert(std::meta::has_linkage(^^exported_methods::X::x));
static_assert(!std::meta::has_module_linkage(^^exported_methods::X::x));
static_assert(!std::meta::has_internal_linkage(^^exported_methods::X::x));
static_assert(std::meta::has_external_linkage(^^exported_methods::X::x));

namespace statics {
struct X {
  static int x;
};
} // namespace statics
static_assert(std::meta::has_linkage(^^statics::X::x));
static_assert(std::meta::has_module_linkage(^^statics::X::x));
static_assert(!std::meta::has_internal_linkage(^^statics::X::x));
static_assert(!std::meta::has_external_linkage(^^statics::X::x));

namespace exported_statics {
export struct X {
  static int x;
};
} // namespace exported_statics
static_assert(std::meta::has_linkage(^^exported_statics::X::x));
static_assert(!std::meta::has_module_linkage(^^exported_statics::X::x));
static_assert(!std::meta::has_internal_linkage(^^exported_statics::X::x));
static_assert(std::meta::has_external_linkage(^^exported_statics::X::x));

namespace fields {
struct X {
  int x;
};
} // namespace fields
static_assert(!std::meta::has_linkage(^^fields::X::x));
static_assert(!std::meta::has_module_linkage(^^fields::X::x));
static_assert(!std::meta::has_internal_linkage(^^fields::X::x));
static_assert(!std::meta::has_external_linkage(^^fields::X::x));

namespace abstract_classes {
struct X {
  virtual int x() = 0;
};
} // namespace abstract_classes
static_assert(std::meta::has_linkage(^^abstract_classes::X::x));
static_assert(std::meta::has_module_linkage(^^abstract_classes::X::x));
static_assert(!std::meta::has_internal_linkage(^^abstract_classes::X::x));
static_assert(!std::meta::has_external_linkage(^^abstract_classes::X::x));

namespace exported_abstract {
export struct X {
  virtual int x() = 0;
};
} // namespace exported_abstract
static_assert(std::meta::has_linkage(^^exported_abstract::X::x));
static_assert(!std::meta::has_module_linkage(^^exported_abstract::X::x));
static_assert(!std::meta::has_internal_linkage(^^exported_abstract::X::x));
static_assert(std::meta::has_external_linkage(^^exported_abstract::X::x));

export inline int answer() { return 42; }
