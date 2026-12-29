/* cf-test
purpose = "A block declaration does not make the function visible in a separate function."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Tag {
  int a;
};
void f() { void Tag(); }
int main() {
  Tag t{42};
  return t.a;
}
