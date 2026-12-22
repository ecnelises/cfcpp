/* cf-test
purpose = "A function parameter name is in scope in a trailing requires-expression"
clauses = ["dcl.spec.auto","basic.scope.param"]
mode = "run"
result = 42
*/
#include <concepts>
struct X {
  int foo() { return 42; }
};
template <class T>
int pick(T x)
  requires requires { x.foo(); }
{
  return x.foo();
}
int pick(...) { return 0; }
int main() { return pick(X{}) + pick(9); }
