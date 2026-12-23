/* cf-test
purpose = "Initialize an injected member in enclosing aggregate order."
clauses = ["class.union.anon","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct S {
  int a;
  union {
    int i;
    int j;
  };
  int x;
};
constexpr S v{.a = 1, .j = 40, .x = 1};
static_assert(v.a + v.j + v.x == 42);
int main() { return v.a + v.j + v.x; }
