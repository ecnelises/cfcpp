/* cf-test
purpose = "A large aggregate and a small target survive a change of storage during swap"
clauses = ["any.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
struct X {
  long long a[8];
  X(int n) : a{n} {}
};
int main() {
  std::any a(std::in_place_type<X>, 40);
  auto b = a;
  b.emplace<int>(42);
  std::swap(a, b);
  return std::any_cast<X &>(b).a[0] + std::any_cast<int>(a) - 40;
}
