/* cf-test
purpose = "An unsuccessful completeness requirement on a forward class preserves its identity."
clauses = ["temp.inst","expr.prim.req"]
mode = "run"
result = 42
*/
template <class T> struct X;
template <class T> struct X<T *> {
  int p;
};
using Y = X<int>;
template <class T>
concept Ready = requires { sizeof(T); };
static_assert(!Ready<Y>);
template <class U> struct X {
  U v;
};
int main() {
  Y y{42};
  return y.v;
}
