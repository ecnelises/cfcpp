/* cf-test
purpose = "Do not deduce the remaining types from an overload set containing a template."
clauses = ["temp.arg.explicit"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class T> T f(T);
template<class R, class T> int g(R (*p)(T)) { return p(41); }
int main() { return g<int>(f); } // cf-fail
