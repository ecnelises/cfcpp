/* cf-test
purpose = "Leave an unused helper called from a cleanup destructor uninstantiated."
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
int main() { return 42; }
