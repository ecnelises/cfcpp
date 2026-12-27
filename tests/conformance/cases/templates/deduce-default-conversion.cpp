/* cf-test
purpose = "Apply the declared constant parameter type to a default before comparison, including class construction and function decay."
clauses = ["temp.deduct.type", "temp.type", "temp.arg.nontype", "conv.func"]
mode = "run"
result = 42
*/
struct Key {
  int n;
  constexpr Key(int value) : n(value) {}
};
int first() { return 1; }
int other() { return 1; }
template<class T, Key K = 42> struct Row {};
template<class T, int (*Fn)() = first> struct Action {};
template<class T> constexpr int pick(Row<T>) { return 20; }
template<class T> constexpr int pick(Action<T>) { return 22; }
constexpr int pick(...) { return 1; }
static_assert(pick(Row<int, Key{41}>{}) == 1);
static_assert(pick(Action<int, other>{}) == 1);
int main() { return pick(Row<int, Key{42}>{}) + pick(Action<int, &first>{}); }
