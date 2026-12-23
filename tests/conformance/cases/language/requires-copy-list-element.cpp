/* cf-test
purpose = "An explicit single-argument constructor can be probed in a dependent requirement"
clauses = ["expr.prim.req.simple","over.match.list"]
mode = "run"
result = 42
*/
struct X {
  explicit X(int) {}
};
struct Y {
  Y(int) {}
};
template <class T> void take(T);
template <class T>
concept FromInt = requires { take<T>({42}); };
static_assert(!FromInt<X> && FromInt<Y>);
int main() { return 42; }
