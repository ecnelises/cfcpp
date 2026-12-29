/* cf-test
purpose = "Match a function returning a class template specialization."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
template<class T> struct R {
  T n;
};
namespace L {
R<int> f(int);
namespace B {
class X {
  friend R<int> L::f(int n);
  int plus(int n) { return n + 1; }
};
} // namespace B
} // namespace L
using namespace L;
using namespace B;
R<int> L::f(int n) {
  X x;
  return {x.plus(n)};
}
int main() { return f(41).n; }
