/* cf-test
purpose = "Removing a dependent value parameter type fails by substitution without discarding an unrelated fallback"
clauses = ["temp.param", "temp.deduct"]
mode = "run"
result = 42
*/
template<bool> struct Select {};
template<> struct Select<true> { using type = int; };
template<class T, typename Select<(sizeof(T) > 1)>::type = 0>
int f(T) { return 40; }
int f(...) { return 2; }
int main() { return f(3) + f('a'); }
