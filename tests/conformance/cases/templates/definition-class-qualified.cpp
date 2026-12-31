/* cf-test
purpose = "Preserve a qualified call through the function parameter."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) { return t.get(42); }
};
namespace N {
struct X {
  int get(int x) { return x; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
