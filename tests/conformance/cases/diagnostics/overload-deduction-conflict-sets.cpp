/* cf-test
purpose = "Reject incompatible deductions from two distinct sets."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
char h(char);
int h();
template<class T> int g(T (*p)(T), T (*q)(T)) { return p(41); }
int main() { return g(f, h); } // cf-fail
