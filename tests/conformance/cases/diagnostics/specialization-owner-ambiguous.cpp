/* cf-test
purpose = "Diagnose distinct class templates imported under one name."
clauses = ["temp.spec", "namespace.udir"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace A {
template<class> struct C {};
} // namespace A
namespace B {
template<class> struct C {};
} // namespace B
using namespace A;
using namespace B;
template<class T> struct C<T *> {}; // cf-fail
int main() { return 42; }
