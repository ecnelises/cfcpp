/* cf-test
purpose = "Reject multiple matching argument types despite an explicit result."
clauses = ["temp.arg.explicit"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
int f(char n) { return 0; }
template<class R, class T> int g(R (*p)(T)) { return p(41); }
int main() { return g<int>(f); } // cf-fail
