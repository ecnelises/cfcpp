/* cf-test
purpose = "Support function parameter packs and folds in semantic modules"
clauses = ["module.interface", "temp.variadic", "expr.prim.fold"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_fn_pack.cppm"]
*/
import semantic_fn_pack;

static_assert(sum_all() == 0);
static_assert(sum_all(10, 20, 12) == 42);
static_assert(sum_all(10, 20.5, 11.5) == 42.0);
static_assert(weighted(2, 10, 5, 6) == 42);
static_assert(offset() == 42);
static_assert(offset(10, 12, 20) == 42);
static_assert(count_args() == 0);
static_assert(count_args(1, 2.0, true, 4L) == 4);
static_assert(vsum(10, 20, 12) == 42);

#if __cplusplus >= 202603L
static_assert(pick_second(10, 42, 99) == 42);
#endif

int main() {
  int a = 10, b = 5, c = 6;
  return (sum_all(a, b, c) == 21 && weighted(2, a, b, c) == 42 &&
          count_args(a, b, c) == 3 && vsum(10, 20, 12) == 42)
             ? 0
             : 1;
}
