/* cf-test
purpose = "Reading an extern const object with no visible initializer is not a constant expression."
clauses = ["expr.const"]
years = [20, 23, 26]
mode = "diagnose"
code = "E.constexpr"
*/
extern const int g;
constexpr int x = g; // cf-fail
const int g = 5;
int main() { return x; }
