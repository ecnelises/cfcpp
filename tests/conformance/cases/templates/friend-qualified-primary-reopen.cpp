/* cf-test
purpose = "Find the primary in an earlier namespace definition."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace L {
class X {
  template<class U> friend int L::f(U);
  int n = 42;
};
} // namespace L
int main() { return L::f(L::X{}); }
