/* cf-test
purpose = "Do not introduce a new primary in a named namespace."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {}
namespace B {
class X {
  template<class U> friend int L::f(U); // cf-fail
  int n = 42;
};
} // namespace B
int main() { return 42; }
