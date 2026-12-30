/* cf-test
purpose = "Reject deduction when neither callback has the correct arity."
clauses = ["temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
void f();
void f(int, int);
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); } // cf-fail
