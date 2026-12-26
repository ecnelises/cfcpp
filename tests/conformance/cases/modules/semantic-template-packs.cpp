/* cf-test
purpose = "Rebind a non-final template pack and preserve the position of function packs across import."
clauses = ["module.interface", "temp.param", "temp.variadic", "temp.deduct.type", "temp.deduct.call", "expr.prim.fold"]
mode = "run"
result = 42
units = ["units/semantic_template_packs.cppm"]
*/
import semantic_template_packs;

static_assert(with_prefix(42) == 42);
static_assert(with_prefix(10L, 12, 20) == 42);
static_assert(with_prefix<short, int>(1L, 20, 21) == 42);
static_assert(with_weight(20, 20) == 42);
static_assert(increment<1, 1>() == 42);
static_assert(with_suffix(42) == 42);
static_assert(with_suffix<short, int>(10, 11, 21L) == 42);
static_assert(count_before() == 42 && count_before(42) == 42);
static_assert(count_before<int, char>(1, 'a', 40) == 42);
static_assert(combine(42) == 42);
static_assert(combine(50, 1, 7) == 42);
static_assert(combine<int, short>(2, 7, 33) == 42);
static_assert(combine<int, long>(10, 15, 20, 3) == 42);
static_assert(lengths<int>(3, 30, 4, 5) == 42);
static_assert(lengths(40, 4, 5) == 42);
static_assert(Accumulator<short>{}.score(18, 22) == 42);
static_assert(Accumulator<int>{}.weighted(2, 20) == 42);
static_assert(Accumulator<int>{}.weighted<short, long>(1, 10, 11, 10) == 42);
#if __cpp_pack_indexing >= 202311L
static_assert(indexed<char, int>('a', 11, 31L) == 42);
static_assert(endpoints<int, char>(11, 'a', 10, 1, 2, 21L) == 42);
#endif
int main() {
  int value = 10;
  return with_suffix<short, int>(value, 11, 21);
}
