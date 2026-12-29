/* cf-test
purpose = "Evaluate a dependent assertion in the constructor when an object is defined."
clauses = ["dcl.fct.def.default"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  M() { static_assert(T::value); }
};
struct O {
  M<T> m;
  O() = default;
};
struct T {
  static constexpr bool value = true;
};
int main() {
  O o;
  return 42;
}
