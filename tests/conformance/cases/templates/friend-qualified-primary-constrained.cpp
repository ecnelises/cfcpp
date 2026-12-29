/* cf-test
purpose = "Compare a renamed template-head constraint."
clauses = ["temp.over.link", "temp.constr.decl"]
mode = "run"
result = 42
*/
namespace L {
template<class T>
  requires(sizeof(T) > 1)
int f(T x) {
  return x.n;
}
} // namespace L
namespace B {
class X {
  template<class U>
    requires(sizeof(U) > 1)
  friend int L::f(U);
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
