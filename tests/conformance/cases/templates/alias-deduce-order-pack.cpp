/* cf-test
purpose = "Order a projected pointer expansion against an unconstrained type expansion."
clauses = ["temp.alias", "temp.variadic", "temp.deduct.type", "temp.func.order"]
mode = "run"
result = 42
*/
template<class... T> struct List {};
template<class... T> using Alias = List<T *...>;
template<class... U> int pick(List<U...>) { return 0; }
template<class... U> int pick(Alias<U...>) { return 40 + sizeof...(U); }
int main() { return pick(List<int *, char *>{}); }
