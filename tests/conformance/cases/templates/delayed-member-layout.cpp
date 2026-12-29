/* cf-test
purpose = "Use the completed layout in the destructor of a member."
clauses = ["dcl.fct.def.default"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  ~M() { static_assert(sizeof(T) >= 1); }
};
struct O {
  M<T> m;
  O() = default;
};
struct T {
  int n = 42;
};
int main() {
  O o;
  return 42;
}
