/* cf-test
purpose = "Use lookup in the bases of the enclosing record."
clauses = ["class.access.nest"]
mode = "run"
result = 42
*/
struct P {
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
