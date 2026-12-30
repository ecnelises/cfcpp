/* cf-test
purpose = "Reject divergent deductions for an inner parameter pack."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
int f(char n) { return 0; }
template<class... Ts> int g(int (*p)(Ts...)) { return p(41); }
int main() { return g(f); } // cf-fail
