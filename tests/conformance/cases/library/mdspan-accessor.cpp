/* cf-test
purpose = "Deduce a stateful accessor and write through a custom handle on a const view."
clauses = ["mdspan.accessor.reqmts", "mdspan.mdspan.overview", "mdspan.mdspan.members"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <mdspan>
#include <type_traits>
struct Handle {
  int *data;
  int first;
};
struct Access {
  using offset_policy = Access;
  using data_handle_type = Handle;
  using element_type = int;
  using reference = int &;
  int bias;
  Access() = delete;
  constexpr Access(int n) : bias(n) {}
  constexpr reference access(Handle h, std::size_t i) const noexcept {
    return h.data[h.first + bias + i * 2];
  }
  constexpr Handle offset(Handle h, std::size_t i) const noexcept {
    return {h.data, h.first + int(i * 2)};
  }
};
int main() {
  int data[16]{};
  using E = std::extents<int, 2, 3>;
  std::mdspan view(Handle{data, 1}, std::layout_left::mapping<E>{}, Access{2});
  static_assert(std::is_same_v<decltype(view),
                               std::mdspan<int, E, std::layout_left, Access>>);
  static_assert(!std::is_default_constructible_v<decltype(view)>);
  const auto &r = view;
  r[1, 2] = 42;
  if (view.data_handle().first != 1 || view.accessor().bias != 2)
    return 1;
  return data[13];
}
