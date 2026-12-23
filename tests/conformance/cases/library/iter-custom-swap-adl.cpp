/* cf-test
purpose = "Prefer the iterator customization found through ADL and discard its result"
clauses = ["iterator.cust.swap"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
namespace user {
struct I {
  int *p;
  int &operator*() const { return *p; }
};
int calls;
int iter_swap(I x, I y) noexcept {
  ++calls;
  int t = *x;
  *x = *y;
  *y = t;
  return 0;
}
} // namespace user
static_assert(noexcept(std::ranges::iter_swap(user::I{}, user::I{})));
int main() {
  int a = 1, b = 41;
  std::ranges::iter_swap(user::I{&a}, user::I{&b});
  return b == 1 ? a + user::calls : 0;
}
