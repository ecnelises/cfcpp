/* cf-test
purpose = "A deleted default constructor does not perform cleanup."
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
  O() = delete;
};
int main() { return 42; }
