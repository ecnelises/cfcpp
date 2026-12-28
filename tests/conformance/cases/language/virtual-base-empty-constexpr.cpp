/* cf-test
purpose = "A single empty virtual base supports a one-past pointer and can be reached at either end of an array element."
clauses = ["class.mi", "expr.add", "expr.const", "expr.static.cast"]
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
constexpr int test() {
  Box values[3]{};
  for (int i = 0; i < 3; ++i) {
    Tag *p = &values[i];
    Empty *q = &values[i];
    if (p + 1 - p != 1 || q + 1 - q != 1 || p + 1 - 1 != p)
      return 1;
    if (static_cast<Tag *>(q) != p)
      return 2;
    if (q->answer() != 42 || values[i].value != 19)
      return 3;
  }
  return 42;
}
static_assert(test() == 42);
int main() { return test(); }
