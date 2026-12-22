/* cf-test
purpose = "A designated initializer can select a non-first union member."
clauses = ["dcl.init.aggr"]
mode = "constexpr"
*/
union U { double n; int i; };
constexpr U u{.i = 42};
static_assert(u.i == 42);
