/* cf-test
purpose = "Inaccessible data, functions and nested types invalidate dependent requirements."
clauses = ["class.access","expr.prim.req"]
mode = "run"
result = 42
*/
class X {
  int n;
  void f();
  using type = int;
};
template <class T>
concept A = requires(T t) { t.n; };
template <class T>
concept B = requires(T t) { t.f(); };
template <class T>
concept C = requires { typename T::type; };
static_assert(!A<X> && !B<X> && !C<X>);
int main() { return 42; }
