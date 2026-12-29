/* cf-test
purpose = "Ignore a variable when looking up an elaborated type."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
int S = 42;
int main() {
  struct S s{S};
  return s.n;
}
