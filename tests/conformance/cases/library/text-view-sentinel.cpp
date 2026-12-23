/* cf-test
purpose = "Deduce a view from a pointer and a distinct sized sentinel."
clauses = ["string.view.cons","string.view.deduct"]
mode = "run"
result = 42
hosted = true
*/
#include <string_view>
struct End {
  char *p;
  friend bool operator==(End end, char *i) { return end.p == i; }
  friend std::ptrdiff_t operator-(End end, char *i) { return end.p - i; }
  friend std::ptrdiff_t operator-(char *i, End end) { return i - end.p; }
};
int main() {
  char a[] = "abc";
  std::basic_string_view v(a, End{a + 2});
  return v == "ab" ? 42 : 1;
}
