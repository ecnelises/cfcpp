/* cf-test
purpose = "A defaulted destructor alone does not require the member destructor body."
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
  ~O() = default;
};
int main() { return 42; }
