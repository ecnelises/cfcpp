/* cf-test
purpose = "Multiple data-bearing bases prevent standard layout even when offsets can be adjusted."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>

struct A {
  int a;
};
struct B {
  int a;
};
struct C : A, B {};
int main() {
  return (!std::is_pointer_interconvertible_with_class(
             static_cast<int C::*>(&B::a)))
             ? 42
             : 1;
}
