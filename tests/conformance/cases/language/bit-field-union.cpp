/* cf-test
purpose = "Assignment can begin the lifetime of a different bit-field union member."
clauses = ["class.bit","class.union"]
mode = "run"
result = 42
*/
union U {
  int x : 7;
  unsigned y : 4;
};
int main() {
  U u{-10};
  u.y = 12;
  return 30 + u.y;
}
