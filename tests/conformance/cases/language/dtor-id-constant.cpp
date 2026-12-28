/* cf-test
purpose = "Invoke a specialized destructor in constant evaluation and at runtime."
clauses = ["expr.prim.id.dtor", "expr.const", "class.union"]
mode = "run"
result = 42
*/
template<class T> struct Value {
  T *n;
  constexpr ~Value() { ++*n; }
};
union Slot {
  Value<int> v;
  constexpr Slot(int *n) : v{n} {}
  constexpr ~Slot() {}
};
constexpr int count() {
  int n = 41;
  Slot s(&n);
  s.v.~Value<int>();
  return n;
}
static_assert(count() == 42);
int main() { return count(); }
