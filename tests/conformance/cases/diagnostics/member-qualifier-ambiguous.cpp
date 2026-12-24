/* cf-test
purpose = "Keep a type-only injected class name ambiguous across specializations."
clauses = ["expr.ref", "temp.local"]
mode = "diagnose"
code = "E.class.ambiguous"
*/
namespace N {
template <int I> struct Base {
  int n;
};
} // namespace N
struct D : N::Base<1>, N::Base<2> {};
int f(D &d) { return d.Base::n; } // cf-fail
