/* cf-test
purpose = "Preserve the full address when the referred object is smaller than a pointer"
clauses = ["class.copy.ctor", "dcl.ref"]
mode = "run"
result = 42
*/
struct Tag {
  int value;
  constexpr Tag() : value(1) {}
  constexpr Tag(const Tag &other) : value(other.value) {}
};
struct Handle { Tag tag; char &value; };
constexpr int test() {
  char x = 40;
  Handle a{{}, x};
  Handle b = a;
  ++b.value;
  return x + b.tag.value;
}
static_assert(test() == 42);
int main() { return test(); }
