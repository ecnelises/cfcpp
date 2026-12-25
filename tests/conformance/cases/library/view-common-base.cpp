/* cf-test
purpose = "When the base is a move-only view, base() transfers ownership only through an rvalue."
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
struct Move : std::ranges::view_base {
  int* data = nullptr;
  Move() = default;
  explicit Move(int* p) : data(p) {}
  Move(Move&&) = default;
  Move& operator=(Move&&) = default;
  int* begin() { return data; }
  End end() { return End{data + 1}; }
};
template<class T> concept CopyBase = requires(T& v) { v.base(); };
int main() {
  int a = 42;
  auto view = std::views::common(Move(&a));
  static_assert(!CopyBase<decltype(view)>);
  static_assert(!std::ranges::range<const decltype(view)>);
  auto input = std::move(view).base();
  return *input.begin();
}
