/* cf-test
purpose = "An outer namespace with the same spelling gets no access."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
namespace A {
template<class U> int f(U x) { return x.n; } // cf-fail
} // namespace A
namespace B {
namespace A {
template<class U> int f(U x) { return x.n; }
} // namespace A
class X {
  template<class U> friend int A::f(U);
  int n = 42;
};
} // namespace B
int main() { return A::f(B::X{}); }
