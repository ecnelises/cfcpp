/* cf-test
purpose = "A one-way converting constructor produces a class prvalue for the scalar arm"
clauses = ["expr.cond","class.conv.ctor"]
mode = "run"
result = 42
*/
struct Value {
  int i;
  constexpr Value(int n) : i(n + 2) {}
};
constexpr int get(bool b) { return (b ? 40 : Value(3)).i; }
static_assert(get(false) == 5);
int main() { return get(true); }
