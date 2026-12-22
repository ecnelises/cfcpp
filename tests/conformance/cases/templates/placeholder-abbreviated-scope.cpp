/* cf-test
purpose = "Abbreviated templates retain parameter scope in an immediate requirement"
clauses = ["dcl.spec.auto","basic.scope.param"]
mode = "run"
result = 42
*/
#include <concepts>
struct X {
  int foo() { return 42; }
};
int pick(auto x)
  requires requires { x.foo(); }
{
  return x.foo();
}
int pick(...) { return 0; }
int main() { return pick(X{}) + pick(9); }
