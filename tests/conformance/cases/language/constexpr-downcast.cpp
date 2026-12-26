/* cf-test
purpose = "Follow the correct base subobject through multiple inheritance, arrays, references and null pointers in constant evaluation."
clauses = ["expr.static.cast", "expr.const", "conv.ptr"]
mode = "run"
result = 42
*/
struct Base {
  int answer = 42;
};
struct Left {
  int pad = 7;
};
struct Pair : Left, Base {};
struct Direct : Base {};
constexpr Pair global{};
constexpr const Base *sub = &global;
static_assert(static_cast<const Pair *>(sub) == &global);
static_assert(static_cast<Pair *>(static_cast<Base *>(nullptr)) == nullptr);
constexpr int value() {
  Pair pairs[2]{};
  Base *b = &pairs[1];
  Base &r = pairs[0];
  Direct d{};
  Base *first = &d;
  return static_cast<Pair *>(b) == &pairs[1] &&
                 &static_cast<Pair &>(r) == pairs &&
                 static_cast<Direct *>(first) == &d
             ? b->answer
             : 1;
}
static_assert(value() == 42);
int main() { return value(); }
