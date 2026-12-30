/* cf-test
purpose = "Preserve a reference to external storage defined later."
clauses = ["dcl.ref"]
mode = "run"
result = 42
*/
extern int x;
constexpr const int &r = x;
int x = 42;
int main() { return r; }
