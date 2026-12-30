/* cf-test
purpose = "Reject a failure in the middle of an otherwise valid array."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside(); // cf-fail
  }
};
constexpr X xs[] = {{42}, {41}, {42}};
int main() { return 42; }
