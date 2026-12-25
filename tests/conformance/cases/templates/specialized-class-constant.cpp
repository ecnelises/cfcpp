/* cf-test
purpose = "Constant expressions with equal values select one full class specialization."
clauses = ["temp.expl.spec", "temp.arg"]
mode = "run"
result = 42
*/
template<int N> struct Value { static int f() { return 1; } };
template<> struct Value<1 + 1> { static int f(); };
int Value<2>::f() { return 41; }
int main() { return Value<2>::f() + Value<1>::f(); }
