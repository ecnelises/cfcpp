/* cf-test
purpose = "A block alias does not defer a non-dependent qualified namespace lookup."
clauses = ["temp.res", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace Known {}
template<class T> void check(T x) {
  using Value = T;
  Known::missing(x); // cf-fail
}
