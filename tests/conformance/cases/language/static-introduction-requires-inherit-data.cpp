/* cf-test
purpose = "Detect an inaccessible base path to a static data read in a dependent requirement."
clauses = ["expr.prim.req.simple", "class.access.base"]
mode = "run"
result = 42
*/
struct B {
public:
  static inline int data = 42;
};
struct Top : private B {};
template<class S>
concept Usable = requires { S::data; };
static_assert(!Usable<Top>);
int main() { return 42; }
