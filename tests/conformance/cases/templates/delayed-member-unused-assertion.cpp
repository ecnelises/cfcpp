/* cf-test
purpose = "Do not require a member constant in an unused constructor."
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
int main() { return 42; }
