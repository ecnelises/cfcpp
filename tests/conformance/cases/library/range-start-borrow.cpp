/* cf-test
purpose = "Allow iterator access to a temporary whose type enables borrowing"
clauses = ["range.range","range.access.begin"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct R {
  int *x;
  int *begin() const { return x; }
  int *end() const { return x + 1; }
};
template <> inline constexpr bool std::ranges::enable_borrowed_range<R> = true;
static_assert(std::ranges::borrowed_range<R>);
int main() {
  int x = 42;
  return *std::ranges::begin(R{&x});
}
