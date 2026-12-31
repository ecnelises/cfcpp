/* cf-test
purpose = "Drop top-level const from the void prvalue type."
clauses = ["expr.type.conv", "dcl.type.decltype"]
mode = "run"
result = 42
*/
int effects;
void touch() { ++effects; }
int main() {
  using V = const void;
  static_assert(__is_same(decltype(V()), void));
  return effects == 0 ? 42 : 1;
}
