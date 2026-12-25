module;
#include <meta>
export module generated;
export struct Row;
consteval {
  std::meta::define_aggregate(^^Row, {
    std::meta::data_member_spec(^^int, {.name = "key"}),
    std::meta::data_member_spec(^^int, {.name = "value"})
  });
}
constexpr int adjust(int n) { return n + 1; }
export template<class T> constexpr int total(T x) {
  constexpr auto fields = std::define_static_array(
      std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::current()));
  int n = 0;
  template for (constexpr auto field : fields) { n += x.[:field:]; }
  return adjust(n);
}
