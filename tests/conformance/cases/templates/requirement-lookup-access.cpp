/* cf-test
purpose = "An inaccessible base conversion invalidates the qualified expression requirement."
clauses = ["expr.prim.req.simple", "class.access.base"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct Child : private Base {};
template <class T>
concept Visible = requires(T &t) { t.Base::n; };
static_assert(!Visible<Child>);
int main() { return 42; }
