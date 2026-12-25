/* cf-test
purpose = "Round-trip trailing parameter packs and sizeof... in alias templates through semantic module interfaces."
clauses = ["module.interface", "temp.alias", "temp.variadic"]
mode = "run"
result = 42
units = ["units/semantic_pack_alias.cppm"]
*/
import semantic_pack_alias;

static_assert(sizeof(AlwaysInt<>) == sizeof(int));
static_assert(sizeof(AlwaysInt<char, double, int>) == sizeof(int));
static_assert(sizeof(First<double, char, int>) == sizeof(double));
static_assert(sizeof(TypeCount<>) == 1);
static_assert(sizeof(TypeCount<int, long, char>) == 4);
static_assert(sizeof(ValueCount<>) == 1);
static_assert(sizeof(ValueCount<10, 20, 30, 40>) == 5);

int main() {
  return int(sizeof(AlwaysInt<>)) + int(sizeof(AlwaysInt<char, double, int>)) +
         int(sizeof(First<double, char, int>)) + int(sizeof(TypeCount<>)) +
         int(sizeof(TypeCount<int, long, char>)) + int(sizeof(ValueCount<>)) +
         int(sizeof(ValueCount<10, 20, 30, 40>)) + 15;
}
