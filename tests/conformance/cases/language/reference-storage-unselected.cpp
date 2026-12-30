/* cf-test
purpose = "Do not check an unselected out-of-bounds reference initializer."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
constexpr int a[] = {1, 42};
constexpr const auto &r = true ? a[1] : a[2];
static_assert(r == 42);
int main() { return r; }
