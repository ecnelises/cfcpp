/* cf-test
purpose = "Reject an explicitly fixed return type matching no function."
clauses = ["temp.arg.explicit"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class R, class T> int g(R (*p)(T)) { return p(41); }
int main() { return g<double>(f); } // cf-fail
