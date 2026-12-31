/* cf-test
purpose = "A constexpr specialization needed for constant evaluation cannot wait for use of the default."
clauses = ["temp.inst", "dcl.fct.default", "expr.const"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> constexpr int read() { return T::value; } // cf-fail
struct Forward;
int run(int value = read<Forward>()) { return value; }
int main() { return 42; }
