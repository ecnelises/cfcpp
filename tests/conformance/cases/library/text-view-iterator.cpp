/* cf-test
purpose = "Deduce a view from a contiguous iterator pair without reading a terminator."
clauses = ["string.view.cons","string.view.deduct"]
mode = "run"
result = 42
hosted = true
*/
#include <string_view>
int main() {
  char arr[] = "abc";
  std::basic_string_view s(arr, arr + 2);
  return s == "ab" && s.data() == arr ? 42 : 1;
}
