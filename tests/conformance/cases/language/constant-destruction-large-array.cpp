/* cf-test
purpose = "Visit a larger array initialized from default member initializers."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "run"
result = 42
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside();
  }
};
struct A {
  int n = 42;
  constexpr ~A() {
    if (n != 42)
      outside();
  }
};
constexpr A arr[20]{};
int main() { return arr[19].n; }
