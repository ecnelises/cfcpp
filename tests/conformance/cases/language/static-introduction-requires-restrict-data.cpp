/* cf-test
purpose = "Detect private introduction of a static data read in a dependent requirement."
clauses = ["expr.prim.req.simple", "class.access.base"]
mode = "run"
result = 42
*/
struct B {
public:
  static inline int data = 42;
};
struct Top : public B {
private:
  using B::data;
};
template<class S>
concept Usable = requires { S::data; };
static_assert(!Usable<Top>);
int main() { return 42; }
