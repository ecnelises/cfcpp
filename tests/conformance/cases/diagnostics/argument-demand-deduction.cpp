/* cf-test
purpose = "An unused default cannot defer deduction of the return type of its initializer."
clauses = ["temp.inst", "dcl.fct.default", "dcl.spec.auto"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> auto read() { return T::value; } // cf-fail
struct Forward;
int run(int value = read<Forward>()) { return value; }
int main() { return 42; }
