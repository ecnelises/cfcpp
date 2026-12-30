/* cf-test
purpose = "Reject deduction when no callback has the required repeated type."
clauses = ["temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(char);
void f(int);
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); } // cf-fail
