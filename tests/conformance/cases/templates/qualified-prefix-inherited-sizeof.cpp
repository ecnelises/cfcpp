/* cf-test
purpose = "Locate an inherited member template in an unevaluated type operand."
clauses = ["temp.names", "expr.sizeof"]
mode = "run"
result = 42
*/
struct Base {
  template<class> struct A {
    int x = 42;
  };
};
struct S : Base {};
int main() { return sizeof(S::template A<int>) == sizeof(int) ? 42 : 1; }
