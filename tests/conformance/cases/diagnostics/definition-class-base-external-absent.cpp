/* cf-test
purpose = "Check the fixed base from the out-of-class definition."
clauses = ["class.member.lookup"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace P {
struct B {
  static int other(int i) { return i; }
};
template<class T> struct A : B {
  int f();
};
} // namespace P
template<class T> int P::A<T>::f() { return get(42); } // cf-fail
int main() { return 42; }
