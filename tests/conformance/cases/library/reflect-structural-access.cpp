/* cf-test
purpose = "All structural bases and data members must be public and non-mutable"
clauses = ["meta.reflection.traits", "meta.unary.prop", "temp.param", "basic.types.general"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct A {
  int n;
};
struct B : private A {};
struct C : A {
  mutable int n;
};
struct D {
  int n;

private:
  static int m;
};
static_assert(!std::is_structural_v<B>);
static_assert(!std::is_structural_v<C>);
static_assert(std::is_structural_v<D>);
int main() { return 42; }
