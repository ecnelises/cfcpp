/* cf-test
purpose = "Activate the nested runtime definition when an outer default is evaluated."
clauses = ["temp.inst", "dcl.fct.default", "expr.call"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int read() { return T::value; } // cf-fail
struct Forward;
int run(int value = read<Forward>()) { return value; }
int outer(int value = run()) { return value; }
int main() { return outer(); }
