/* cf-test
purpose = "Prefer the guest definition to an imported C symbol with the same spelling."
clauses = ["expr.call", "dcl.link"]
mode = "run"
result = 42
*/
extern "C" int rand() { return 42; }
int main() {
  auto f = &rand;
  return f();
}
