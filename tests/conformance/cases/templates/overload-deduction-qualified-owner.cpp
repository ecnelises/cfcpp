/* cf-test
purpose = "Match a namespace-qualified owner in a callback type."
clauses = ["over.over", "temp.deduct.type"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  int f(int x) { return x + 1; }
  void f();
};
} // namespace N
template<class T> int g(T (N::A::*p)(T)) { return (N::A{}.*p)(41); }
int main() { return g(&N::A::f); }
