/* cf-test
purpose = "Check complement in a requires-expression without calling the conversion."
clauses = ["over.built", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T>
concept Has = requires(T t) { ~t; };
struct C {
  operator int() const;
};
struct D {
  explicit operator int() const;
};
static_assert(Has<C> && !Has<D>);
int main() { return 42; }
