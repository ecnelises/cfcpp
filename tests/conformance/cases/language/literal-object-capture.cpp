/* cf-test
purpose = "Form a literal closure with a by-value capture."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
constexpr auto v = [n = 42] { return n; };
int main() { return v(); }
