/* cf-test
purpose = "Use the format precision for shortest output and single-rounding input."
clauses = ["stdfloat.syn", "charconv.from.chars", "charconv.to.chars"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <charconv>
#include <stdfloat>
#include <string_view>
template <class T> bool test(T x, std::string_view expected) {
  char b[60];
  auto a = std::to_chars(b, b + 60, x);
  if (a.ec != std::errc{} || std::string_view(b, a.ptr - b) != expected)
    return false;
  T y{};
  auto c = std::from_chars(b, a.ptr, y);
  return !int(c.ec) && c.ptr == a.ptr && x == y;
}
int main() {
  if (!test(0.1f32, "0.1") || !test(1e-45f32, "1e-45"))
    return 1;
  if (!test(0.1f64, "0.1") || !test(5e-324F64, "5e-324"))
    return 2;
  const char s[] = "1.000000059604644775390625000000001";
  std::float32_t f;
  auto last = s + sizeof(s) - 1;
  auto r = std::from_chars(s, last, f);
  return r.ptr == last && f == 0x1.000002p0f32 ? 42 : 3;
}
