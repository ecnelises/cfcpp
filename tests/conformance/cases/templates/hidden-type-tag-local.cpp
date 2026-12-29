/* cf-test
purpose = "A local object does not hide an elaborated class name."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
struct M {
  int a;
};
int main() {
  int M = 1;
  struct M x{42};
  return x.a;
}
