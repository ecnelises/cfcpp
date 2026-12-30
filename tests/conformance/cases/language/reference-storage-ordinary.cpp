/* cf-test
purpose = "Keep an array element reference in its original array."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
constexpr int a[] = {1, 42};
constexpr const int &r = a[1];
static_assert(&r - a == 1);
int main() { return r; }
