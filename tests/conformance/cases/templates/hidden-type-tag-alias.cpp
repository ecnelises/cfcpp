/* cf-test
purpose = "An elaborated class name can appear in a member alias."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
struct M {};
struct X {
  int M;
  using A = struct M;
  A a;
};
int main() { return sizeof(X) > 1 ? 42 : 1; }
