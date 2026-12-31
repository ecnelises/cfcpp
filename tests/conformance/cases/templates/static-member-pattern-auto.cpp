/* cf-test
purpose = "Deduce a different result type for a specialized member variable."
clauses = ["temp.spec", "dcl.spec.auto"]
mode = "run"
result = 42
*/
struct A {
  template<class U> static constexpr auto v = 0;
};
template<class U> constexpr auto A::v<U *> = 42L;
int main() { return A::v<int *>; }
