/* cf-test
purpose = "A user-defined sized sentinel supplies the extent without conversion to size_t."
clauses = ["span.cons","span.deduct"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
struct Limit {
  int *end;
  friend bool operator==(int *p, Limit s) { return p == s.end; }
  friend std::ptrdiff_t operator-(Limit s, int *p) { return s.end - p; }
  friend std::ptrdiff_t operator-(int *p, Limit s) { return p - s.end; }
};
int main() {
  int a[]{0, 40, 2};
  std::span s(a + 1, Limit{a + 3});
  return s.front() + s.back();
}
