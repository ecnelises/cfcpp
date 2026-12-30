/* cf-test
purpose = "Reject the deleted function selected after deduction."
clauses = ["temp.deduct.call", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
int f(int) = delete;
int f(char);
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); } // cf-fail
