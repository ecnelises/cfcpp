/* cf-test
purpose = "Match a forwarding reference on an lvalue instantiation."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T &&x) { return x.n; }
} // namespace L
class X {
  template<class U> friend int L::f(U &&);
  int n = 42;
};
int main() {
  X x;
  return L::f(x);
}
