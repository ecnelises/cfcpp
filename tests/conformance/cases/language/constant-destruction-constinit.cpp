/* cf-test
purpose = "Do not require constant destruction for a constinit definition."
clauses = ["dcl.constexpr", "dcl.constinit"]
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
constinit X x{41};
int main() { return x.n + 1; }
