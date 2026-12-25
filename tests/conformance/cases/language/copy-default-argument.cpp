/* cf-test
purpose = "An omitted trailing parameter still selects the user-written copy constructor for copy-initialization."
clauses = ["class.copy.ctor", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Item {
  int n;
  constexpr Item() : n(1) {}
  constexpr Item(const Item& other, int extra = 41) : n(other.n + extra) {}
};
constexpr int test() {
  Item first;
  Item second = first;
  return second.n;
}
static_assert(test() == 42);
int main() { return test(); }
