/* cf-test
purpose = "Handle a zero-width significand, ties in subnormal results and rounding to the smallest normal value."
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
  auto h = std::chars_format::hex;
  if (!read("1.0000000000001p-1075", 0x1p-1074, h) ||
      !read("1.8p-1074", 0x1p-1073, h) ||
      !read("1.4p-1073", 0x1p-1073, h))
    return 1;
  if (!read("1.000002p-150", 0x1p-149f, h) ||
      !read("1.fffffep-127", 0x1p-126f, h))
    return 2;
  const char tiny[] = "-1p-1075";
  double value = 42;
  auto last = tiny + sizeof(tiny) - 1;
  auto result = std::from_chars(tiny, last, value, h);
  return result.ptr == last && result.ec == std::errc::result_out_of_range &&
                 value == 42
             ? 42
             : 3;
}
