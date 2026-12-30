/* cf-test
purpose = "Form a literal closure without captures."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
constexpr auto v = [] { return 42; };
int main() { return v(); }
