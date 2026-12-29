/* cf-test
purpose = "Count an earlier parameter pack in a trailing default."
clauses = ["dcl.fct.default", "temp.variadic"]
mode = "run"
result = 42
*/
template<class... Ts> int f(Ts... xs, int x = sizeof...(xs)) { return x + 40; }
int main() { return f<char, int>(1, 2); }
