/* cf-test
purpose = "Diagnose a qualified namespace lookup failure inside an unused function template even with a dependent call argument."
clauses = ["temp.res", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace ns {
int present(int x) { return x; }
} // namespace ns
template <class T> int call(T value) {
  return ns::missing(value); // cf-fail
}
namespace ns {
int missing(int x) { return x; }
} // namespace ns
