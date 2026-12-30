/* cf-test
purpose = "Detect an inaccessible base path to a static function call in a dependent requirement."
clauses = ["expr.prim.req.simple", "class.access.base"]
mode = "run"
result = 42
*/
struct B {
public:
  static constexpr int f(int i) { return i + 1; }
};
struct Top : private B {};
template<class S>
concept Usable = requires { S::f(41); };
static_assert(!Usable<Top>);
int main() { return 42; }
