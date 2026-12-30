/* cf-test
purpose = "Permit forming a pointer just past the array."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
constexpr int a[] = {1, 42};
constexpr const int *p = &a[2];
static_assert(p - a == 2);
int main() { return p[-1]; }
