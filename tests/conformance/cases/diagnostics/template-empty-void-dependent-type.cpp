/* cf-test
purpose = "Reject a dependent void parameter when forming a function type alias."
clauses = ["temp.alias"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> using A = T;

template<class U> using F = int(A<U>); // cf-fail
F<void> *p;
int main() { return 42; }
