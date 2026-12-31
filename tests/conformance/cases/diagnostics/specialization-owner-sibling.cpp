/* cf-test
purpose = "Reject a specialization outside an enclosing namespace despite an active directive."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.scope"
*/
namespace A {
template<class> struct C {};
} // namespace A
namespace B {
using namespace A;
template<class T> struct C<T *> {}; // cf-fail
} // namespace B
int main() { return 42; }
