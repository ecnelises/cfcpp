/* cf-test
purpose = "Reject a namespace template used as a nonexistent member."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct A {};
template<class> constexpr int n = 0;
template<class T> constexpr int A::n<T *> = 42; // cf-fail
int main() { return 42; }
