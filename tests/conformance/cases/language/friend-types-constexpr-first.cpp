/* cf-test
purpose = "Keep the granting class when constexpr precedes friend."
clauses = ["class.friend", "basic.lookup.argdep"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
class X {
  int n = 42;
  constexpr friend int get(X x) { return x.n; }
};
static_assert(get(X{}) == 42);
int main() { return get(X{}); }
