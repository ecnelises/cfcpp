/* cf-test
purpose = "Discard an already void prvalue in an explicit static cast."
clauses = ["expr.type.conv"]
mode = "run"
result = 42
*/
int effects;
void touch() { ++effects; }
int main() {
  static_cast<void>(void());
  return effects == 0 ? 42 : 1;
}
