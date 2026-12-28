/* cf-test
purpose = "Round decimal significands on either side of a full word, including halfway and carry cases."
clauses = ["charconv.from.chars"]
reference_requires = { __cpp_lib_to_chars = 201611 }
mode = "run"
result = 42
*/
#include <charconv>
template <class T, decltype(sizeof(0)) N>
bool read(const char (&s)[N], T expected, std::chars_format mode) {
  T value = 0;
  auto last = s + N - 1;
  auto result = std::from_chars(s, last, value, mode);
  return result.ptr == last && result.ec == std::errc{} && value == expected;
}
int main() {
  auto g = std::chars_format::general;
  if (!read("0.10000000000000001", 0x1.999999999999ap-4, g) ||
      !read("0.125", 0.125f, g) || !read("25e-2", 0.25, g))
    return 1;
  // At 2^62 the halfway offsets are 512 and 1536. These midpoints
  // round in opposite directions. Repeat at the next power of two.
  if (!read("4611686018427388416", 0x1p62, g) ||
      !read("4611686018427389440", 0x1.0000000000002p62, g) ||
      !read("9223372036854776832", 0x1p63, g) ||
      !read("9223372036854776833", 0x1.0000000000001p63, g))
    return 2;
  if (!read("-16777217", -0x1p24f, g) || !read("16777219", 0x1.000004p24f, g))
    return 3;
  return 42;
}
