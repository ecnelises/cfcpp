/* cf-test
purpose = "Bind an array row without narrowing its enclosing array."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
constexpr int x[][2] = {{1, 2}, {42, 4}};
constexpr const auto &row = x[1];
static_assert(&row - x == 1);
int main() { return row[0]; }
