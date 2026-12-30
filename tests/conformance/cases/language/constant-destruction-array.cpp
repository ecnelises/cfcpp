/* cf-test
purpose = "Visit all elements of a valid array."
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
constexpr X xs[] = {{42}, {42}};
int main() { return xs[1].n; }
