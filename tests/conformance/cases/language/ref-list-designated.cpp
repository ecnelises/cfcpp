/* cf-test
purpose = "Use designators when initializing the result of a reference binding"
clauses = ["dcl.init.list","dcl.init.ref"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
int main() {
  X &&x = {.n = 42};
  return x.n;
}
