/* cf-test
purpose = "An alias returning a reference cannot supply a destructor type."
clauses = ["expr.prim.id.dtor", "class.dtor"]
mode = "diagnose"
code = "E.dtor.type"
*/
struct S {};
template<class T> using Alias = T &;
void bad(S *p) { p->~Alias<S>(); } // cf-fail
int main() { return 42; }
