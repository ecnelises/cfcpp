/* cf-test
purpose = "Permit the nested class to name an inherited protected field."
clauses = ["class.access.nest"]
mode = "run"
result = 42
*/
class P {
protected:
  int n;
};
struct A : P {
  struct B {
    decltype(n) x;
  };
};
int main() {
  using X = A::B;
  return X{42}.x;
}
