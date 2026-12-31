/* cf-test
purpose = "Do not attach a new pattern to a primary in an enclosing non-inline namespace from its child."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.scope"
*/
namespace A {
template<class> struct C {};
template<class T> struct C<T *> {};
} // namespace A
namespace A::B {
template<class T> struct C<T **> {}; // cf-fail
} // namespace A::B
int main() { return 42; }
