module;
#include <meta>
export module injected_slot;

export template <class T> struct Slot {
  int original;
};
consteval {
  std::meta::define_aggregate(
      ^^Slot<int>,
      {
          std::meta::data_member_spec(^^int,
                                      {
                                          .name = "key"}),
          std::meta::data_member_spec(^^int, {
                                                 .name = "value"})});
}
export using Pair = Slot<int>;
export constexpr Pair seed{17, 22};
export int read(Pair p) { return p.key + p.value; }
