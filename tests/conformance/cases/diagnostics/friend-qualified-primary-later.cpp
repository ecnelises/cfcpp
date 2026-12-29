/* cf-test
purpose = "A subsequent declaration cannot supply a missing primary."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {}
namespace B {
struct X {
  template<class V> friend int L::f(V); // cf-fail
};
} // namespace B
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
int main() { return 42; }
