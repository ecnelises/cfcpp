/* cf-test
purpose = "Reject direct reflection of a constant template parameter"
clauses = ["expr.reflect"]
mode = "diagnose"
code = "E.reflect.parameter"
years = [26]
*/
template <int n> struct X {
  static constexpr auto v = ^^n; // cf-fail
};
auto v = X<42>::v;
