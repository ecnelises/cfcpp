/* cf-test
purpose = "Require the qualified primary to have the written return type."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
template<class T> int f(T x) { return x.n; }
} // namespace L
namespace B {
class X {
  template<class U> friend long L::f(U); // cf-fail
  int n = 42;
};
} // namespace B
int main() { return 42; }
