/* cf-test
purpose = "Reject a signature conflicting with an earlier argument."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T v, T (*p)(T)) { return p(41); }
int main() { return g('a', f); } // cf-fail
