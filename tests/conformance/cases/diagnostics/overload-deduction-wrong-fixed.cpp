/* cf-test
purpose = "Reject deduction if all results differ from a fixed return type."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
bool f(int);
char f(char);
template<class T> int g(int (*p)(T)) { return p(41); }
int main() { return g(f); } // cf-fail
