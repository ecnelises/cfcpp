/* cf-test
purpose = "Initialize a field from a byte parameter in a constructor."
clauses = ["basic.indet", "dcl.init"]
mode = "run"
result = 42
*/
struct S {
  unsigned char c;
  S(unsigned char x) : c(x) {}
};
int main() {
  unsigned char u;
  S s(u);
  s.c = 42;
  return s.c;
}
