/* cf-test
purpose = "A block function does not hide an elaborated class name."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
struct Tag {
  int a;
};
int main() {
  void Tag();
  struct Tag t{42};
  return t.a;
}
