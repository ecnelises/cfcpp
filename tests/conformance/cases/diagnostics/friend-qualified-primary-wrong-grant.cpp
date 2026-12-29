/* cf-test
purpose = "Do not give the grantor namespace a new friend when a different namespace was named."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
namespace A {
template<class U> int f(U);
}
namespace B {
template<class V> int f(V x) { return x.n; } // cf-fail
class X {
  template<class U> friend int A::f(U);
  int n = 42;
};
} // namespace B
int main() { return B::f(B::X{}); }
