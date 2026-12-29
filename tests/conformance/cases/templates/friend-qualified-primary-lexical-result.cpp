/* cf-test
purpose = "Look up an alias in the lexical scope of the friend declaration."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
namespace L {
using R = int;
template<class T> R f(T x) { return x.n; }
} // namespace L
namespace H {
using R = long;
namespace B {
using R = int;
class X {
  int n = 42;
  template<class T> friend R L::f(T);
};
} // namespace B
} // namespace H
int main() { return L::f(H::B::X{}); }
