/* cf-test
purpose = "Reject a second definition using a dependent equivalent pointer."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> using Ptr = T *;
template<class T> int f(Ptr<T>) { return 1; }
template<class T> int f(T *) { return 2; } // cf-fail
int main() { return 42; }
