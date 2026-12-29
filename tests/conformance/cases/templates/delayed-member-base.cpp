/* cf-test
purpose = "Apply the same timing to a defaulted constructor with a base class."
clauses = ["dcl.fct.def.default"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  ~M() { T t; }
};
struct O : M<T> {
  O() = default;
};
struct T {
  int n = 42;
};
int main() {
  O o;
  return 42;
}
