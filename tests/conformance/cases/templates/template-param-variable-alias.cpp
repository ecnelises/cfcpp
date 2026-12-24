/* cf-test
purpose = "Use a variable specialization in a dependent array bound."
clauses = ["temp.arg.template", "temp.alias"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int count = 6;
template <template <class> auto N> using Row = int[N<int>];
static_assert(sizeof(Row<count>) == 24);
int main() { return 42; }
