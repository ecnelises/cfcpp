/* cf-test
purpose = "A dependent bit-field can contain padding beyond the width of unsigned."
clauses = ["class.bit"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  unsigned n : sizeof(T) * 8 + 9;
};
int main() {
  Box<int> b{};
  b.n = 42;
  return b.n;
}
