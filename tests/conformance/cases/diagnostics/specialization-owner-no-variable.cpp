/* cf-test
purpose = "Reject a variable specialization without a primary."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> constexpr int v<T *> = 42; // cf-fail
int main() { return 42; }
