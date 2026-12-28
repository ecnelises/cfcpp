/* cf-test
purpose = "Retain the origin of a zero-size virtual base and its one-past value across constant and immediate initializers."
clauses = ["class.mi", "expr.add", "expr.const", "dcl.constexpr"]
years = [26]
mode = "run"
result = 42
*/
struct Empty {
  constexpr int answer() const { return 42; }
};
struct Tag : Empty {};
struct Box : virtual Tag {
  int value = 19;
};
constexpr Box values[2]{};
constexpr const Tag *first = &values[1];
consteval const Tag *end() {
  const Tag *p = &values[1];
  return p + 1;
}
constexpr const Tag *last = end();
static_assert(last - first == 1 && last - 1 == first);
static_assert(first->answer() == 42);
int main() { return end() - first == 1 ? (last - 1)->answer() : 1; }
