/* cf-test
purpose = "Ordinary value lookup continues to select a local variable."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Tag {
  using Value = int;
};
using Key = Tag;
int main() {
  int Key = 42;
  return Key;
}
