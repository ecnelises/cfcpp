/* cf-test
purpose = "Use a template through a namespace alias in a type declaration"
clauses = ["namespace.alias"]
mode = "run"
result = 42
*/
namespace s {
namespace r {
template <class T> struct B {
  T n;
};
} // namespace r
namespace r::x {
int n = 42;
}
} // namespace s
namespace q = s::r;
int main() {
  q::B<int> b{42};
  return b.n;
}
