/* cf-test
purpose = "Detect private introduction of a static function call in a dependent requirement."
clauses = ["expr.prim.req.simple", "class.access.base"]
mode = "run"
result = 42
*/
struct B {
public:
  static constexpr int f(int i) { return i + 1; }
};
struct Top : public B {
private:
  using B::f;
};
template<class S>
concept Usable = requires { S::f(41); };
static_assert(!Usable<Top>);
int main() { return 42; }
