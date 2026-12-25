/* cf-test
purpose = "A nested definition failure in a dependent alias remains a required diagnostic during a probe."
clauses = ["meta.reflection.substitute", "temp.inst", "temp.deduct"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<int N> struct Inner {
  static_assert(N > 0); // cf-fail
  using type = int;
};
template<class T, int N> using Alias = typename Inner<N>::type;
constexpr bool ok = can_substitute(^^Alias, {^^char, reflect_constant(0)});
