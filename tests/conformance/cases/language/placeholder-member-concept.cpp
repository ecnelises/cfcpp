/* cf-test
purpose = "Reject a dependent reference to ambiguous members by substitution."
clauses = ["basic.scope.scope", "expr.prim.req"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int _, _;
};
struct Y {
  int _;
};
template <class T>
concept Single = requires(T t) { t._; };
static_assert(!Single<X> && Single<Y>);
int main() { return 42; }
