/* cf-test
purpose = "Reject a definition in an unrelated namespace."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.template.scope"
*/
namespace N {
template<class T> struct X {
  struct S;
};
} // namespace N
namespace M {
template<class T> struct N::X<T>::S { // cf-fail
  T n;
};
} // namespace M
int main() { return 42; }
