/* cf-test
purpose = "Subtracting two pointers to the same mutable array is a permitted constant evaluation"
clauses = ["temp.param","temp.arg.nontype","expr.const","expr.add"]
mode = "run"
result = 42
*/
int values[2] = {1, 42};
constexpr int *p = values + 1;
static_assert(p - values == 1);
int main() { return *p; }
