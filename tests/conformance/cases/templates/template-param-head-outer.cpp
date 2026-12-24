/* cf-test
purpose = "Bind an inner default in the lexical context of the outer template."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class T> constexpr int n = sizeof(T);
template <class U, template <class = U> auto V> int f() { return V<> + 40; }
int main() { return f<short, n>(); }
