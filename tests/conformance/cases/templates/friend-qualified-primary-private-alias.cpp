/* cf-test
purpose = "Resolve the return type in the class granting access."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  using I = int;
  template<class U> friend I L::f(U);
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
