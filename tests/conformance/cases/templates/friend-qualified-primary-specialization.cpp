/* cf-test
purpose = "An explicit specialization inherits friendship from its primary."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U);
  int n = 42;
};
} // namespace B
template<> int L::f(B::X x) { return x.n; }
int main() { return L::f(B::X{}); }
