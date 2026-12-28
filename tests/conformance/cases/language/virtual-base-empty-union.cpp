/* cf-test
purpose = "Follow an empty virtual base in an active array member without entering a different union alternative."
clauses = ["class.mi", "expr.add", "expr.const", "class.union"]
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
union U {
  Box items[2];
  long long other;
};
constexpr int test() {
  U u{.items = {}};
  Tag *p = &u.items[1];
  if (p + 1 - p != 1 || p != static_cast<Tag *>(&u.items[1]))
    return 1;
  return p->answer();
}
static_assert(test() == 42);
int main() { return test(); }
