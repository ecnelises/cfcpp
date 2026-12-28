/* cf-test
purpose = "Link separately defined members and combine module-attached and global function signatures."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_defined.cppm"]
mode = "run"
result = 42
*/
import interop.definition;
int main() {
  packet::Word word{10};
  if (word.get() != 12 || packet::Word::bias != 2 || extract(word) != 10)
    return 1;
  return packet::add(word, {25}, packet::Mode::read, {4});
}
