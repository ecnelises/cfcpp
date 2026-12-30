/* cf-test
purpose = "Convert a void pointer to a sufficiently large integral type."
clauses = ["expr.cast", "expr.type.conv"]
mode = "run"
result = 42
*/
void *p;
using Word = unsigned long long;
int main() {
  auto u = Word(p);
  return 42;
}
