/* cf-test
purpose = "Support parameter pack fold expressions in semantic templates"
clauses = ["module.interface", "temp.variadic", "expr.prim.fold"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_fold.cppm"]
*/
import semantic_fold;

static_assert(sum_v<> == 0);
static_assert(sum_v<10, 20, 12> == 42);
static_assert(diff_left_v<10, 3, 2> == 5);
static_assert(diff_right_v<10, 3, 2> == 9);
static_assert(total_size_v<> == 0ul);
static_assert(total_size_v<char, int, double> ==
              sizeof(char) + sizeof(int) + sizeof(double));
static_assert(AllWide<>);
static_assert(AllWide<int, double>);
static_assert(!AllWide<int, char>);
static_assert(PackStats<>::all_wide);
static_assert(!PackStats<>::any_wide);
static_assert(PackStats<int, double>::all_wide);
static_assert(!PackStats<int, char>::all_wide);
static_assert(PackStats<int, char>::any_wide);
static_assert(weighted_sum<1, 2, 3>(7) == 42);

int main() {
  int w = weighted_sum<2, 4, 1>(6);
  return (w == 42 && sum_v<10, 32> == 42 && diff_left_v<10, 3, 2> == 5 &&
          diff_right_v<10, 3, 2> == 9)
             ? 0
             : 1;
}
