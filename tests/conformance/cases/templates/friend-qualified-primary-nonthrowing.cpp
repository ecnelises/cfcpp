/* cf-test
purpose = "Accept equivalent nonthrowing declarations."
clauses = ["temp.friend", "except.spec"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T x) noexcept { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U) noexcept(true);
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
