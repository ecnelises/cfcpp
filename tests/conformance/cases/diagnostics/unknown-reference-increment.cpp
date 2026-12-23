/* cf-test
purpose = "Reject increments of runtime objects during constant evaluation."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
constexpr int f(int &v) { return ++v; } // cf-fail
void g(int &v) { static_assert(f(v) == 42); } // cf-call
int main() { return 42; }
