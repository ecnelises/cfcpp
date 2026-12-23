/* cf-test
purpose = "A three-argument ADL customization can return void."
clauses = ["time.parse"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
namespace mine {
struct V {
  int n;
};
void from_stream(std::istream &s, const char *f, V &v) {
  s >> v.n;
  if (*f == 'a')
    v.n += 2;
}
} // namespace mine
int main() {
  std::istringstream s("40");
  mine::V v{};
  s >> std::chrono::parse("a", v);
  return v.n;
}
