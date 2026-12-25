/* cf-test
purpose = "A failure inside an instantiated function with a deduced result escapes a substitution probe."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.inst", "dcl.spec.auto"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> auto broken(T value) {
  static_assert(sizeof(T) == 0); // cf-fail
  return value;
}
constexpr bool ok = can_substitute(^^broken, {^^int});
