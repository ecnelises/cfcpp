/* cf-test
purpose = "A fixed class alias does not extend ADL to later declarations."
clauses = ["temp.dep.candidate", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N {
struct A {};
} // namespace N
template <class T> struct S {
  using Alias = T;
  using Fixed = N::A;
  int f() {
    Fixed v = N::A{};
    return pick(v); // cf-fail
  }
};
namespace N {
int pick(A) { return 42; }
} // namespace N
int main() { return S<N::A>{}.f(); }
