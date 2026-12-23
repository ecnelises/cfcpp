/* cf-test
purpose = "Compute an omitted designated member from an earlier supplied value"
clauses = ["dcl.init.aggr","class.mem"]
mode = "run"
result = 42
hosted = false
*/
struct S {
  int x;
  int y = x + 2;
  int z = 0;
};
constexpr S s{.x = 20, .z = 20};
static_assert(s.y == 22);
int main() { return s.z + s.y; }
