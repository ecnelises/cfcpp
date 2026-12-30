/* cf-test
purpose = "Accept a member variable template specialization in a dependent requirement."
clauses = ["expr.prim.req.simple", "class.access.base"]
mode = "run"
result = 42
*/
struct B {
protected:
  template<class T> static inline T v = T(42);
};
struct Top : private B {
public:
  using B::v;
};
template<class S>
concept Usable = requires { S::template v<int>; };
static_assert(Usable<Top>);
int main() { return 42; }
