/* cf-test
purpose = "Exercise integral conversion and type information in each advertised constant evaluation mode."
clauses = ["version.syn", "charconv.to.chars", "charconv.from.chars", "type.info"]
mode = "run"
result = 42
*/
#include <charconv>
#include <typeinfo>

static_assert(__cpp_lib_to_chars >= 201611L);
#if __cplusplus >= 202302L
static_assert(__cpp_lib_constexpr_charconv >= 202207L);
static_assert(__cpp_lib_constexpr_typeinfo >= 202106L);
static_assert(typeid(int) == typeid(const int) && typeid(int) != typeid(long));
constexpr
#endif
    int round_trip(int value) {
  char bytes[8]{};
  auto write = std::to_chars(bytes, bytes + 8, value, 16);
  int result = 0;
  auto read = std::from_chars(bytes, write.ptr, result, 16);
#if __cplusplus >= 202603L
  static_assert(__cpp_lib_to_chars >= 202306L);
  if (!write || !read)
    return -1;
#endif
  return read.ptr == write.ptr ? result : -2;
}
#if __cplusplus >= 202302L
static_assert(round_trip(-42) == -42);
#endif
int main() { return round_trip(42); }
