/* cf-test
purpose = "Resolve local direct initialization after pack expansion, including zero arguments."
clauses = ["module.import", "dcl.init", "temp.variadic", "temp.inst"]
units = ["units/semantic_block_init.cppm"]
mode = "run"
result = 42
*/
import semantic_block_init;
struct Pair {
  int value;
  constexpr explicit Pair(int x, int y) : value(x + y) {}
};
struct Default { int value = 42; };
static_assert(construct<Default>() == 42);
static_assert(construct<Pair>(12, 30) == 42);
static_assert(scalar<int>() == 0);
static_assert(scalar<int>(41) == 41);
static_assert(assign(42) == 42);
int main() { return construct<Pair>(assign(40), 2); }
