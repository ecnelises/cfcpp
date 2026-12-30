/* cf-test
purpose = "Associate the enumeration through a type alias."
clauses = ["stmt.ranged", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
enum class Tag { value };
using Alias = Tag;
int a[2] = {19, 23};
int *begin(Alias &) { return a; }
int *end(Alias &) { return a + 2; }
} // namespace N
int main() {
  N::Alias t{};
  int s = 0;
  for (int x : t)
    s += x;
  return s;
}
