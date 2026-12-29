/* cf-test
purpose = "Diagnose use of the subobject move with an incomplete type."
clauses = ["class.copy.ctor"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class T> struct M {
  M() {}
  M(M &&) { T t; } // cf-fail
};
struct O {
  M<T> m;
  O() = default;
  O(O &&) = default;
};
int main() {
  O o;
  O p(static_cast<O &&>(o));
  return 42;
}
