/* cf-test
purpose = "Deduce an array bound in a list-initialized type conversion"
clauses = ["expr.type.conv", "dcl.init.aggr"]
mode = "run"
result = 42
*/
using A = int[];
static_assert(sizeof(A{1, 2, 3}) == 3 * sizeof(int));
int main() { return A{40, 2}[0] + A{1, 2, 3}[1]; }
