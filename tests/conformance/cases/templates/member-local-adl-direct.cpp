/* cf-test
purpose = "Allow ADL after instantiation for a dependent member-function local."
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
    T v = N::A{};
    return pick(v);
  }
};
namespace N {
int pick(A) { return 42; }
} // namespace N
int main() { return S<N::A>{}.f(); }
