/* cf-test
purpose = "Assignment through a base reference preserves the value of the derived member."
clauses = ["class.copy.assign", "class.derived", "cpp.pragma"]
mode = "run"
result = 42
*/
struct alignas(16) Header { char tag; };
#pragma pack(push, 1)
struct Message : Header { int n; };
#pragma pack(pop)
constexpr int update() {
  Message m{{3}, 40};
  Message source{{2}, 11};
  const Header &h = source;
  static_cast<Header &>(m) = h;
  return m.n + m.tag;
}
static_assert(update() == 42);
int main() { return update(); }
