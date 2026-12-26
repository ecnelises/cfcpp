/* cf-test
purpose = "Semantic modules support if, else-if, and if constexpr return statements across ordinary functions, function templates, and class template methods."
clauses = ["module.interface", "stmt.if"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_if_return.cppm"]
*/
import semantic_if_return;

static_assert(clamp_min(10, 15) == 15);
static_assert(clamp_min(20, 15) == 20);
static_assert(classify(-3) == -1);
static_assert(classify(0) == 0);
static_assert(classify(5) == 1);
static_assert(dispatch_size(Big{}) == 30);
static_assert(dispatch_size(Small{}) == 12);
static_assert(abs_val(-7) == 7);
static_assert(abs_val(7) == 7);

constexpr OrderedPair<int> op = OrderedPair<int>{9, 3}.ordered();
static_assert(op.a == 3 && op.b == 9);

int main() {
  Big b{};
  Small s{};
  OrderedPair<int> rop = OrderedPair<int>{9, 3}.ordered();
  bool ok = clamp_min(10, 15) == 15 && clamp_min(20, 15) == 20 &&
            classify(-3) == -1 && classify(0) == 0 && classify(5) == 1 &&
            abs_val(-7) == 7 && abs_val(7) == 7 && rop.a == 3 && rop.b == 9;
  return ok ? dispatch_size(b) + dispatch_size(s) : 1;
}
