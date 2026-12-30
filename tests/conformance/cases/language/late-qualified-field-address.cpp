/* cf-test
purpose = "Form a pointer to the injected member in a template initializer."
clauses = ["expr.prim.id", "expr.unary.op"]
mode = "run"
result = 42
*/
template<class T> struct K {
  static constexpr auto p = &T::x;
};
struct A {
  union {
    int x;
    long y;
  };
};
int main() { return K<A>::p != nullptr ? 42 : 0; }
