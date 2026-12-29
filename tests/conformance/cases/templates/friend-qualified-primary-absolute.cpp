/* cf-test
purpose = "Resolve an explicitly rooted namespace qualifier."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend int ::L::f(U);
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
