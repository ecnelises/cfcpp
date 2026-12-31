/* cf-test
purpose = "Call a local object with a dependent type."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    auto get = t;
    return get(42);
  }
};
namespace N {
struct X {
  int operator()(int x) { return x; }
};
} // namespace N
int main() { return A<N::X>{}.f({}); }
