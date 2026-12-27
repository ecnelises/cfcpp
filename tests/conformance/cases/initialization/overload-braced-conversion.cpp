/* cf-test
purpose = "Compare the final standard sequences after a common conversion in a single-element list."
clauses = ["over.ics.list", "over.ics.rank", "class.conv.fct"]
mode = "run"
result = 42
*/
struct Value {
  constexpr operator short() const { return 42; }
};
constexpr int pick(int n) { return n; }
constexpr int pick(long) { return 0; }
static_assert(pick(Value{}) == 42);
static_assert(pick({Value{}}) == 42);
struct Pointer {
  int *p;
  constexpr operator int *() const { return p; }
};
constexpr int read(int *p) { return *p; }
constexpr int read(const int *) { return 0; }
int main() {
  int n = pick({Value{}});
  return read({Pointer{&n}});
}
