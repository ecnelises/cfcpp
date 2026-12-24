/* cf-test
purpose = "Preserve neighboring known fields when storing an unknown unsigned char."
clauses = ["basic.indet", "class.bit"]
mode = "run"
result = 42
*/
struct S {
  unsigned char a : 3, b : 5;
};
int main() {
  S s{2, 30};
  unsigned char x;
  s.b = x;
  return s.a + 40;
}
