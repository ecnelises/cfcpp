/* cf-test
purpose = "A mutable sized access and a const unsized access select different common iterator representations."
clauses = ["range.common.overview", "range.common.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
struct Input : std::ranges::view_base {
  int* data;
  int* begin() const { return data; }
  End end() const { return End{data + 2}; }
  unsigned size() { return 2; }
};
int main() {
  int a[]{20, 22};
  auto view = std::views::common(Input{{}, a});
  const auto& cv = view;
  static_assert(std::same_as<decltype(view.end()), int*>);
  static_assert(std::same_as<decltype(cv.end()), std::common_iterator<int*, End>>);
  return view.end()[-1] + *cv.begin();
}
