/* cf-test
purpose = "A local class does not defer a non-dependent qualified namespace lookup."
clauses = ["temp.res", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace Known {}
template<class T> void check() {
  struct Local { T value; };
  Known::Missing value; // cf-fail
}
