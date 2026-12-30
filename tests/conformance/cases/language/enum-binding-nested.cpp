/* cf-test
purpose = "Resolve a qualified enum through a global namespace and a class."
clauses = ["dcl.type.elab", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  enum E { v = 42 };
};
} // namespace N
int main() {
  enum ::N::A::E e = N::A::v;
  return int(e);
}
