/* cf-test
purpose = "A scoped enumeration cannot be used as a C++26 pack index."
clauses = ["expr.prim.pack.index"]
mode = "diagnose"
code = "E.template.pack.index"
years = [26]
*/
enum class Idx { Zero = 0, One = 1 };
template <class... Ts>
constexpr auto invalid(Ts... xs) {
  return xs...[Idx::One]; // cf-fail
}
constexpr int value = invalid(10, 20);
