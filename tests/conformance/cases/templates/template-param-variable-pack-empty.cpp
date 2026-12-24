/* cf-test
purpose = "Support an empty pack of variable templates."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <template <class> auto... V> int f() { return (42 + ... + V<int>); }
int main() { return f<>(); }
