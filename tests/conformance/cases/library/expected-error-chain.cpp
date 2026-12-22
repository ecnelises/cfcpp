/* cf-test
purpose = "A failed chain skips and_then, transforms its error and recovers exactly once."
clauses = ["expected.object.monadic"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
int main() {
  int calls = 0;
  std::expected<int, long> x(std::unexpect, 20);
  auto y = x.and_then([&](int n) {
              ++calls;
              return std::expected<int, long>(n);
            })
               .transform_error([&](long e) {
                 ++calls;
                 return int(e + 1);
               })
               .or_else([&](int e) {
                 ++calls;
                 return std::expected<int, short>(e + 19);
               });
  return calls + *y;
}
