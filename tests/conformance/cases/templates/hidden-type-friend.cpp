/* cf-test
purpose = "An ADL-only namespace function does not hide an unrelated class."
clauses = ["basic.lookup.unqual", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct Tag {
  int a;
};
struct X {
  friend int Tag(X) { return 42; }
};
int main() {
  Tag t{42};
  return t.a;
}
