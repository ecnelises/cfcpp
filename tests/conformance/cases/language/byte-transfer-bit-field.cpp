/* cf-test
purpose = "Assign one unknown byte field to another without disturbing known fields."
clauses = ["basic.indet", "class.bit"]
mode = "run"
result = 42
*/
struct S {
  unsigned char a : 3, b : 3, c : 2;
};
int main() {
  S s;
  s.c = 2;
  s.b = s.a;
  s.a = 5;
  s.b = 0;
  return s.a * 8 + s.c;
}
