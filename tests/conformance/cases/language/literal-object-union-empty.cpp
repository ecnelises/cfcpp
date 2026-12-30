/* cf-test
purpose = "Initialize an empty union."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
union Y {};
constexpr Y v{};
int main() { return 42; }
