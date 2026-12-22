/* cf-test
purpose = "A simple requirement on a function with declared return type needs no definition."
clauses = ["temp.inst","expr.prim.req"]
mode = "constexpr"
*/
template<class T> int accessible(T x) { return x.missing; }
template<class T> concept Valid = requires(T v) { accessible(v); };
static_assert(Valid<int>);
