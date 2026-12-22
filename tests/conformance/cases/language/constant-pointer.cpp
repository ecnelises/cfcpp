/* cf-test
purpose = "One-past pointers into an array can be formed and subtracted without dereference."
clauses = ["expr.add","expr.const"]
mode = "run"
result = 30
*/
constexpr int values[3] = {10, 20, 30};
constexpr const int* past = values + 3;
static_assert(past - values == 3);
int main() { return *(past - 1); }
