/* cf-test
purpose = "A variable template cannot omit a non-defaulted parameter after a default."
clauses = ["temp.param", "temp.pre"]
mode = "diagnose"
code = "E.template.parameter"
*/
template<class T = int, int N> inline constexpr int x = N; // cf-fail
int main() { return 42; }
