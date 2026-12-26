/* cf-test
purpose = "Rebind compound, nested and simultaneous expansions in function signatures, folds and call arguments after import."
clauses = ["module.interface", "temp.variadic", "temp.deduct.type", "expr.prim.fold", "temp.inst"]
mode = "run"
result = 42
units = ["units/semantic_template_expansions.cppm"]
*/
import semantic_template_expansions;

static_assert(unpack() == 0 && unpack(Box<int>{10}, Box<long>{32}) == 42);
static_assert(nested(Box<Box<int>>{{8}}, Box<Box<short>>{{34}}) == 42);
static_assert(repeated(Pair<int, int>{1, 9}, Pair<long, long>{30, 2}) == 42);
static_assert(fields(Pair<short, long>{2, 8}, Pair<long, int>{21, 11}) == 42);
static_assert(ending(42) == 42 && ending<int>(Box<int>{9}, 33L) == 42);
static_assert(typed<Box>(Box<char>{10}, Box<short>{29}) == 42);
static_assert(tags() == 0 && tags(Tag<10>{}, Tag<30>{}) == 42);
static_assert(dot(42) == 42 && dot<int, short>(2, 4, 2, 10L, 5) == 42);
static_assert(products(42) == 42 && products<int>(6, 12, 5L) == 42);
static_assert(combined(8, 6L) == 42 && counted(18L, 20) == 42);
static_assert(right(10, 11) == 42 && comma() == 42);
static_assert(Frame<short>{}.read(Box<int>{12}, Box<long>{28}) == 42);
#if __cpp_pack_indexing >= 202311L
static_assert(indexed_sum(10, 12L) == 42);
#endif
int main() {
  int n = 10;
  return products<int, int>(2, 4, 2, n, 5L);
}
