/* cf-test
purpose = "Use an out-of-line static data member definition in an exported namespace."
clauses = ["module.unit", "basic.link", "module.import", "class.static.data"]
units = ["units/native_link_named.cppm"]
mode = "run"
result = 42
*/
import interop.packet;
int main() {
  packet::Word word{10};
  if (word.get() != 12 || packet::Word::bias != 2 || extract(word) != 10)
    return 1;
  return packet::add(word, {25}, packet::Mode::read, {4});
}
