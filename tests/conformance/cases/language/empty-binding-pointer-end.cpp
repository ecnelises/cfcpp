/* cf-test
purpose = "Pass the address of the end position as a pointer."
clauses = ["expr.const", "expr.add"]
mode = "run"
result = 42
*/
constexpr int remaining(const int *first, const int *end) {
  return end - first;
}
constexpr int a[2]{1, 42};
static_assert(remaining(a, &a[2]) == 2);
int main() { return remaining(a, &a[2]) + 40; }
