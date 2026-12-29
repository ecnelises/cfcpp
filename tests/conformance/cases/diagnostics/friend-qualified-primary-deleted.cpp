/* cf-test
purpose = "Reject a qualified friend declared as a deleted definition."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U) = delete; // cf-fail
  int n = 42;
};
} // namespace B
int main() { return 42; }
