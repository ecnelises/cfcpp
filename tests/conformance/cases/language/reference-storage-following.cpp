/* cf-test
purpose = "Retain access to a following array element through the address of the first reference."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
constexpr int a[] = {42, 3};
constexpr const int &r = a[0];
static_assert(*(&r + 1) == 3);
int main() { return r; }
