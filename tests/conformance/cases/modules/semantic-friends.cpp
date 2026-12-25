/* cf-test
purpose = "Round-trip friend classes and friend functions through semantic module interfaces while enforcing access for non-friends."
clauses = ["module.interface", "class.friend"]
mode = "run"
result = 42
units = ["units/semantic_friends.cppm"]
*/
import semantic_friends;

int main() {
  Vault v(21);
  return Auditor::inspect(v) + peek(v);
}
