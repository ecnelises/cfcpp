/* cf-test
purpose = "A pointer to data member can act as a visitor"
clauses = ["variant.visit"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct A {
  int x;
};
int main() {
  std::variant<A, A> a(std::in_place_index<1>, A{42});
  return std::visit(&A::x, a);
}
