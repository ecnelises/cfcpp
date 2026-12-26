/* cf-test
purpose = "Semantic templates support sizeof and alignof on fundamental scalar types and parenthesized or unparenthesized sizeof on expressions (including unevaluated dereference of null pointers)."
clauses = ["module.interface", "expr.sizeof", "expr.alignof"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_sizeof.cppm"]
*/
import semantic_sizeof;

static_assert(FitsInLongLong<int>);
static_assert(FitsInLongLong<double>);
static_assert(type_ratio<int> == sizeof(int) + alignof(double));

constexpr int check_all() {
  int *np = nullptr;
  SizedBuf<short> sb{};
  int a = query_sizes<char>(1); // 1 + 1 + sizeof(int) + alignof(double) = 14
  int b = expr_sizes<char>('a', 'b'); // sizeof(int) + sizeof(char) = 5
  int c = ptr_sizes<int>(np);         // 4 + 4 = 8 (unevaluated)
  int d = sb.total_bytes();           // 8
  int e = sb.elem_bytes();            // 2
  // 14 + 5 + 8 + 8 + 2 = 37; + 5 = 42
  return a + b + c + d + e + 5;
}

static_assert(check_all() == 42);

int main() { return check_all(); }
