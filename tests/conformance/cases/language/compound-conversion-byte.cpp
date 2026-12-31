/* cf-test
purpose = "Convert a promoted result back to the unsigned byte before storing it."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct X {
  unsigned char c = 255;
  operator unsigned char &() { return c; }
};
int main() {
  X v;
  v += 43;
  return v.c;
}
