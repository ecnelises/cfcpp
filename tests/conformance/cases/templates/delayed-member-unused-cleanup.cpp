/* cf-test
purpose = "Do not request a cleanup destructor for an unused defaulted construction."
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
int main() { return 42; }
