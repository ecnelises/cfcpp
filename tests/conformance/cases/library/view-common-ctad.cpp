/* cf-test
purpose = "Deduction for a non-view lvalue stores a reference and leaves the original object in control."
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
struct Input {
  int* data;
  int* begin() { return data; }
  End end() { return End{data + 1}; }
};
int main() {
  int a = 42, b = 0;
  Input input{&b};
  std::ranges::common_view view{input};
  static_assert(std::same_as<decltype(view.base()), std::ranges::ref_view<Input>>);
  input.data = &a;
  return *view.begin();
}
