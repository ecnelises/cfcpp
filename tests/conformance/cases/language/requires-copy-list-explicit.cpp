/* cf-test
purpose = "Copy-list-initialization selecting an explicit constructor makes the requirement unsatisfied"
clauses = ["expr.prim.req.simple","over.match.list"]
mode = "run"
result = 42
*/
struct X {
  explicit X() = default;
};
struct Y {
  Y() = default;
};
template <class T> void accept(T);
template <class T>
concept Implicit = requires { accept<T>({}); };
static_assert(!Implicit<X> && Implicit<Y>);
int main() { return 42; }
