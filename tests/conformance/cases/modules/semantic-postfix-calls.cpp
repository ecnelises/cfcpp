/* cf-test
purpose = "Semantic modules support postfix member calls, inherited this-> calls, and unary dereference/address-of in DependentValue."
clauses = ["module.interface", "expr.call", "expr.unary.op"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_postfix_calls.cppm"]
*/
import semantic_postfix_calls;

constexpr Pair<int> a{2, 3};
constexpr Pair<int> b{1, 2};
constexpr Child<int> c{{4, 5}, 6};
constexpr int arr[3] = {10, 20, 32};

static_assert(combine(a, &b) == 19);
static_assert(c.total() == 15);
static_assert(eval_pair(a, &b) == 8);
static_assert(deref_add(arr, 2) == 42);
static_assert(a.via_addr() == 5);
static_assert(read_ptr(&arr[2]) == 32);

int main() {
  Pair<int> ra{2, 3};
  Pair<int> rb{1, 2};
  Child<int> rc{{4, 5}, 6};
  int rarr[3] = {10, 20, 32};
  int r = combine(ra, &rb) + rc.total() + eval_pair(ra, &rb);
  bool ok = deref_add(rarr, 2) == 42 && ra.via_addr() == 5 &&
            read_ptr(&rarr[2]) == 32;
  return ok ? r : 1;
}
