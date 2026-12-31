/* cf-test
purpose = "Use the template parameter in the body of a generic lambda."
clauses = ["expr.prim.lambda.capture", "expr.prim.lambda"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f() {
    return []<class get>(get g) { return get(42); }(42);
  }
};
int main() { return A<int>{}.f(); }
