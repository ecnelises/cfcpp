/* cf-test
purpose = "Check a lifetime-extended temporary initialized with a safe value."
clauses = ["dcl.constexpr", "class.temporary"]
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
constexpr const X &x = X{42};
int main() { return x.n; }
