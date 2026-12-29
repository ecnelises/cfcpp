/* cf-test
purpose = "A nested class may name a private enclosing member."
clauses = ["class.access.nest"]
mode = "run"
result = 42
*/
struct A {
private:
  int n;

public:
  struct B {
    decltype(n) x;
  };
};
int main() {
  using X = A::B;
  return X{42}.x;
}
