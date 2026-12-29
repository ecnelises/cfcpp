/* cf-test
purpose = "A qualified name cannot find an earlier friend through argument-dependent lookup."
clauses = ["class.friend", "dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
struct A {
  template<class U> friend int f(U);
};
struct B {
  template<class V> friend int L::f(V); // cf-fail
};
} // namespace L
int main() { return 42; }
