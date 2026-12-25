/* cf-test
purpose = "A specialization uses defaults from the primary and keeps its own constexpr status"
clauses = ["temp.expl.spec", "dcl.fct.default"]
mode = "constexpr"
*/
template<class T> int get(T x = 40) { return x; }
template<> constexpr int get<int>(int x) { return x + 2; }
static_assert(get<int>() == 42);
