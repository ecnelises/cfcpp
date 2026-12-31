/* cf-test
purpose = "Obtain a dependent argument from a data member."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  T field{};
  int f(T t) { return get(field); }
};
namespace N {
struct X {
  int n = 42;
  friend int get(X x) { return x.n; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
