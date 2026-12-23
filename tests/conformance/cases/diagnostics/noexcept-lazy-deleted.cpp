/* cf-test
purpose = "The selected default constructor requires a condition that names a deleted constructor."
clauses = ["temp.inst","except.spec"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct A {
  A() = delete;
};
template <class T> struct X {
  X() noexcept(noexcept(T())) {} // cf-fail
};
int main() { X<A> x; }
