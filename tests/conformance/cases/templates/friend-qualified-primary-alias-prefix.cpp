/* cf-test
purpose = "Follow an alias on the first component of a longer qualifier."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace H::L {
template<class T> int f(T x) { return x.n; }
} // namespace H::L
namespace N = H;
namespace B {
class X {
  template<class U> friend int N::L::f(U);
  int n = 42;
};
} // namespace B
int main() { return H::L::f(B::X{}); }
