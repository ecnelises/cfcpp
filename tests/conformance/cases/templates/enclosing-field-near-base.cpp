/* cf-test
purpose = "An inherited member of the inner class takes precedence."
clauses = ["class.access.nest"]
mode = "run"
result = 42
*/
struct P {
  double n;
};
struct A {
  int n;
  struct B : P {
    decltype(n) x;
  };
};
int main() { return sizeof(A::B) + 26; }
