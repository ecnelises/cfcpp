/* cf-test
purpose = "An ordinary declaration still observes a local variable hiding a class."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.parse"
*/
struct Tag {
  int n;
};
int main() {
  int Tag = 0;
  Tag x; // cf-fail
  return 42;
}
