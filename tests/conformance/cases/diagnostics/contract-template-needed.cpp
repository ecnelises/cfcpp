/* cf-test
purpose = "Instantiate a selected specialization's predicate."
clauses = ["dcl.contract.func", "temp.inst"]
mode = "diagnose"
code = "E.sema"
years = [26]
*/
template <class T> int f(T n) pre(n.check()) { return 42; } // cf-fail
int main() { return f(1); }
