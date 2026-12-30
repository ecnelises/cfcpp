/* cf-test
purpose = "Check prefix and postfix validity without evaluating conversions."
clauses = ["over.built", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T>
concept Has = requires(T t) {
  ++t;
  t--;
};
struct C {
  operator int &();
};
struct D {
  operator const int &();
};
static_assert(Has<C> && !Has<D>);
int main() { return 42; }
