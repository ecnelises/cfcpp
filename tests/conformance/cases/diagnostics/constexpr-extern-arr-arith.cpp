/* cf-test
purpose = "Pointer arithmetic on an extern array of unknown bound is not a constant expression."
clauses = ["expr.const"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.constexpr"
*/
extern int a[];
constexpr int *get() { return a + 1; } // cf-fail
constexpr int *p = get();
int a[3] = {1, 2, 3};
int main() { return p != nullptr; }
