/* cf-test
purpose = "Resolve a private nested class in a definition outside its namespace."
clauses = ["basic.scope.class"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct M {
  int i = 42;
};
class A {
  struct B;

public:
  static int f();
};
} // namespace N
struct N::A::B : N::M<N::A::B> {};
int N::A::f() { return B{}.i; }
int main() { return N::A::f(); }
