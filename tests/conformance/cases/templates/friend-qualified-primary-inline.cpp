/* cf-test
purpose = "Match an enclosing namespace qualifier to one inline child."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
inline namespace v {
template<class T> int f(T x) { return x.n; }
} // namespace v
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U);
  int n = 42;
};
} // namespace B
int main() { return L::f(B::X{}); }
