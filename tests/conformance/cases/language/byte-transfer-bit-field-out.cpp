/* cf-test
purpose = "Copy an unknown bit field to a full byte."
clauses = ["basic.indet", "class.bit"]
mode = "run"
result = 42
*/
struct S {
  unsigned char a : 4, b : 4;
};
int main() {
  S s;
  unsigned char y = s.b;
  y = 42;
  return y;
}
