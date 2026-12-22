/* cf-test
purpose = "Two placeholder parameters in an abbreviated function template deduce independently."
clauses = ["dcl.spec.auto","temp.deduct.call"]
mode = "constexpr"
*/
constexpr auto add(auto x, auto y) { return x + y; }
static_assert(add(1, 2.5) == 3.5);
static_assert(add(5L, 3) == 8);
