/* cf-test
purpose = "Memberwise copy of a reference to a large object copies only its binding"
clauses = ["class.copy.ctor", "dcl.ref"]
mode = "run"
result = 42
*/
struct Tag {
  int value;
  constexpr Tag() : value(2) {}
  constexpr Tag(const Tag &other) : value(other.value) {}
};
struct Big { int values[120]; };
struct Handle { Tag tag; Big &object; };
constexpr int test() {
  Big box{};
  Handle a{{}, box};
  Handle b = a;
  b.object.values[119] = 40;
  return a.object.values[119] + b.tag.value;
}
static_assert(test() == 42);
int main() { return test(); }
