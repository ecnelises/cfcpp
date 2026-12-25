/* cf-test
purpose = "Move a non-trivial object with a reference to an array without touching array storage"
clauses = ["class.copy.ctor", "dcl.ref"]
mode = "run"
result = 42
*/
struct Tag {
  int n = 0;
  Tag() = default;
  Tag(Tag &&other) : n(other.n + 2) {}
};
struct Handle { Tag tag; int (&data)[16]; };
int main() {
  int values[16]{40};
  Handle a{{}, values};
  Handle b = static_cast<Handle &&>(a);
  b.data[15] = b.tag.n;
  return a.data[0] + values[15];
}
