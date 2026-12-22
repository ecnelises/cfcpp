/* cf-test
purpose = "A reference parameter keeps its array bound and const qualification"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
constexpr int x[] = {19, 23};
template <auto &a> constexpr int sum() { return a[0] + a[1]; }
static_assert(sum<x>() == 42);
int main() { return sum<x>(); }
