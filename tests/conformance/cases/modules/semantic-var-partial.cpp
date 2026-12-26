/* cf-test
purpose = "Preserve partial variable template specializations (pointer, const pointer, array bound, repeated parameter, and constrained) with partial ordering in semantic modules."
clauses = ["temp.deduct.partial", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_var_partial.cppm"]
*/
import semantic_var_partial;

static_assert(!is_ptr_v<int>);
static_assert(is_ptr_v<int *>);
static_assert(rank_v<int> == 0);
static_assert(rank_v<int *> == 1);
static_assert(rank_v<const int *> == 2);
static_assert(extent_v<int> == 0);
static_assert(extent_v<int[5]> == 5);
static_assert(!is_same_v<int, double>);
static_assert(is_same_v<int, int>);
static_assert(pick_v<char *> == 0);
static_assert(pick_v<int *> == 4);

int main() {
  if (is_ptr_v<int> || !is_ptr_v<int *> || rank_v<int> != 0 ||
      rank_v<int *> != 1 || rank_v<const int *> != 2 || extent_v<int> != 0 ||
      extent_v<int[5]> != 5 || is_same_v<int, double> || !is_same_v<int, int> ||
      pick_v<char *> != 0 || pick_v<int *> != 4)
    return 1;
  return 42;
}
