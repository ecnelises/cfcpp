/* cf-test
purpose = "The used destructor must still check its assertion."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.static_assert"
*/
struct T;
template<class U> struct M {
  ~M() { static_assert(U::k); } // cf-fail
};
struct O {
  M<T> m;
  O() = default;
};
struct T {
  static constexpr bool k = false;
};
int main() {
  O o;
  return 42;
}
