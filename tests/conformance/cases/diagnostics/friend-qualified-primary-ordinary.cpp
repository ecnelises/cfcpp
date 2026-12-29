/* cf-test
purpose = "A non-template function does not supply a primary template."
clauses = ["class.friend", "temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
int f(int) { return 42; }
} // namespace L
namespace B {
class X {
  template<class U> friend int L::f(U); // cf-fail
  int n = 42;
};
} // namespace B
int main() { return 42; }
