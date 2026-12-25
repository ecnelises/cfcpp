/* cf-test
purpose = "The sized path obtains the end from the beginning and size without querying the sentinel."
clauses = ["range.common.overview", "range.common.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
struct Input {
  int* data;
  int calls = 0;
  int* begin() { return data; }
  End end() { ++calls; return End{data + 2}; }
  unsigned size() const { return 2; }
};
int main() {
  int a[]{21, 42};
  Input input{a};
  auto view = std::views::common(input);
  auto end = view.end();
  return input.calls == 0 && end == a + 2 ? end[-1] : 1;
}
