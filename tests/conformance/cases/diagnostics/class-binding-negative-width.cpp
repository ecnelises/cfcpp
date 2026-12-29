/* cf-test
purpose = "Substitution makes the bit-field width negative."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.width"
*/
template<class T> struct Box {
  int x : int(sizeof(T)) - 2; // cf-fail
};
int main() {
  Box<char> b{};
  return 42;
}
