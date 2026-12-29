/* cf-test
purpose = "Generate the constructor cleanup after the argument is complete."
clauses = ["dcl.fct.def.default"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  ~M() { T t; }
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
