/* cf-test
purpose = "Require a more specialized pattern in a qualified member definition."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.template.specialization"
*/
namespace NS {
template<class X> struct A {
  template<class U> static constexpr int v = 0;
};
} // namespace NS
template<class X> template<class U> constexpr int NS::A<X>::v<U> = 0; // cf-fail
int main() { return NS::A<int>::v<int *>; }
