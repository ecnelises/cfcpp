/* cf-test
purpose = "Postincrement returns the old field and compound assignment changes only its target."
clauses = ["class.bit","expr.post.incr"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 4, y : 7;
};
int main() {
  S s{2, 30};
  int old = s.x++;
  s.y += 7;
  return old + s.x + s.y;
}
