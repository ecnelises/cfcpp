/* cf-test
purpose = "Reject incompatible successful trials with no other deduction source."
clauses = ["temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int x) { return x + 1; }
char f(char) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); } // cf-fail
