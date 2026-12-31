/* cf-test
purpose = "Preserve the dependence of an enclosing class alias for ADL."
clauses = ["temp.dep.candidate", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
struct A {};
} // namespace N
template <class T> struct S {
  using Alias = T;
  using Fixed = N::A;
  int f() {
    Alias v = N::A{};
    return pick(v);
  }
};
namespace N {
int pick(A) { return 42; }
} // namespace N
int main() { return S<N::A>{}.f(); }
