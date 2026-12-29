/* cf-test
purpose = "Diagnose use of the subobject copy with an incomplete type."
clauses = ["class.copy.ctor"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class T> struct M {
  M() {}
  M(const M &) { T t; } // cf-fail
};
struct O {
  M<T> m;
  O() = default;
  O(const O &) = default;
};
int main() {
  O o;
  O p(o);
  return 42;
}
