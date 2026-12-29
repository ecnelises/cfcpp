/* cf-test
purpose = "A defaulted declaration alone need not instantiate a subobject constructor."
clauses = ["dcl.fct.def.default"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  M() { T t; }
};
struct O {
  M<T> m;
  O() = default;
};
int main() { return 42; }
