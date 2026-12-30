/* cf-test
purpose = "Promote a converted unsigned char to int."
clauses = ["over.built", "conv.prom"]
mode = "run"
result = 42
*/
#include <type_traits>
struct C {
  operator unsigned char() const { return 41; }
};
int main() {
  static_assert(std::is_same_v<decltype(+C{}), int>);
  return +C{} + 1;
}
