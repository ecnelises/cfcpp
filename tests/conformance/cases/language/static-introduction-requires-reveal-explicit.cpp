/* cf-test
purpose = "Accept a static function call with explicit template arguments in a dependent requirement."
clauses = ["expr.prim.req.simple", "class.access.base"]
mode = "run"
result = 42
*/
struct B {
protected:
  template<class T> static constexpr int g(T i) { return i + 1; }
};
struct Top : private B {
public:
  using B::g;
};
template<class S>
concept Usable = requires { S::template g<int>(41); };
static_assert(Usable<Top>);
int main() { return 42; }
