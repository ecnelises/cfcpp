/* cf-test
purpose = "Start the friend qualifier in the nearest enclosing namespace."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace C::L {
template<class T> int f(T x) { return x.n; }
} // namespace C::L
namespace C::B {
class X {
  template<class U> friend int L::f(U);
  int n = 42;
};
} // namespace C::B
int main() { return C::L::f(C::B::X{}); }
