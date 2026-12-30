/* cf-test
purpose = "Do not impose the constexpr destruction rule on a plain const object."
clauses = ["dcl.constexpr"]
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
const X x{41};
int main() { return x.n + 1; }
