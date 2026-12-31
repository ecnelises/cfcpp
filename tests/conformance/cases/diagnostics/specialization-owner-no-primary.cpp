/* cf-test
purpose = "Reject a class specialization without a primary."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S<T *> {}; // cf-fail
int main() { return 42; }
