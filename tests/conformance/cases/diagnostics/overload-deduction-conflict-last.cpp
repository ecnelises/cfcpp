/* cf-test
purpose = "Reject a signature conflicting with a later argument."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(T (*p)(T), T v) { return p(41); }
int main() { return g(f, 'a'); } // cf-fail
