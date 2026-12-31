/* cf-test
purpose = "A requires-expression observes constraints of inherited callable conversions."
clauses = ["over.call.object", "expr.prim.req", "temp.constr"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
template<class T> struct Holder {
  operator Fn() const requires (sizeof(T) == 1) { return add; }
};
template<class T> struct Task : Holder<T> {};
template<class T> concept Callable = requires(T t) { t(40); };
static_assert(Callable<Task<char>> && !Callable<Task<int>>);
int main() { return Task<char>{}(40); }
