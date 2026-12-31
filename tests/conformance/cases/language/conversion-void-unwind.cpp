/* cf-test
purpose = "Propagate an exception from the selected void branch."
clauses = ["expr.type.conv", "expr.cond"]
mode = "run"
result = 42
*/
int effects;
void touch() { ++effects; }
int main() {
  try {
    false ? void() : throw 1;
  } catch (int i) {
    effects += i;
  }
  return effects == 1 ? 42 : 1;
}
