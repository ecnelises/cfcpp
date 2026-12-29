/* cf-test
purpose = "Use an alias for a function pointer in a trailing return type."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  int n;
};
using H = A (*)(int);
H f();
} // namespace N
auto N::f() -> H {
  return [](int i) -> A { return {i}; };
}
int main() { return N::f()(42).n; }
