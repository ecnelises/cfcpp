/* cf-test
purpose = "The second argument is evaluated once even when the first is null."
clauses = ["meta.member", "expr.call"]
mode = "run"
result = 42
*/
#include <type_traits>
struct A {
  int x;
  int y;
};
struct B {
  int a;
  int b;
};
int k = 0;
int B::*pick() {
  ++k;
  return &B::b;
}
int main() {
  return (!std::is_corresponding_member(static_cast<int A::*>(nullptr),
                                        pick()) &&
          k == 1)
             ? 42
             : 1;
}
