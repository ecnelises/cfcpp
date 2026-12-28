/* cf-test
purpose = "A local variable does not hide the type before a scope resolution operator."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Tag {
  using Type = int;
};
using Name = Tag;
int main() {
  int Name = 1;
  Name::Type value = 41;
  return value + Name;
}
