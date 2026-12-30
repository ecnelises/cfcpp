/* cf-test
purpose = "Binding a reference to an existing object does not destroy that object."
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
constinit X x{41};
constexpr const X &r = x;
int main() { return r.n + 1; }
