/* cf-test
purpose = "Deduce a member pointer from one method before selecting another overloaded method."
clauses = ["dcl.type.auto.deduct", "over.over"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct S {
  int f(int n) const { return n + 1; }
  int f(double) const { return 0; }
  int g(int n) const { return n + 2; }
};
int main() {
  auto items = {&S::f, &S::g};
  return (S{}.*items.begin()[0])(41);
}
