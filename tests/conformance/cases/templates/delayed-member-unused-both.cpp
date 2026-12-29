/* cf-test
purpose = "Leave both defaulted members on demand."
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
  ~O() = default;
};
int main() { return 42; }
