/* cf-test
purpose = "Excess width is padding and the following field retains its value."
clauses = ["class.bit"]
mode = "run"
result = 42
*/
struct S {
  unsigned char x : 10;
  unsigned char y : 6;
};
int main() {
  S s{40, 2};
  return s.x + s.y;
}
