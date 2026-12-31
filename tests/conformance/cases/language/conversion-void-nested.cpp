/* cf-test
purpose = "Sequence nested discarded operands before the final call."
clauses = ["expr.type.conv", "expr.comma"]
mode = "run"
result = 42
*/
int effects;
void touch() { ++effects; }
int main() {
  (void(), (void(), touch()));
  return effects == 1 ? 42 : 1;
}
