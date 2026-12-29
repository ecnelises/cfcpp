/* cf-test
purpose = "Reject a template-head with the wrong number of parameters."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U, class V> friend int L::f(U); // cf-fail
  int n = 42;
};
} // namespace B
int main() { return 42; }
