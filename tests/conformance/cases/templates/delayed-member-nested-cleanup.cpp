/* cf-test
purpose = "Instantiate the member destructor and its cleanup helper on use."
clauses = ["dcl.fct.def.default"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  ~M() { destroy(); }
  void destroy() { T t; }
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
