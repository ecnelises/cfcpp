/* cf-test
purpose = "Do not require the base destructor before the constructor body is needed."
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
int main() { return 42; }
