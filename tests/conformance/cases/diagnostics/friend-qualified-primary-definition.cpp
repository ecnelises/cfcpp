/* cf-test
purpose = "Reject an in-class definition with a qualified friend name."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U) { // cf-fail
    return 42;
  }
  int n = 42;
};
} // namespace B
int main() { return 42; }
