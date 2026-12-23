/* cf-test
purpose = "Use the original namespace for members of an explicit class specialization"
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
namespace A {
template <class T> struct S {
  int n = 1;
};
constexpr int k = 42;
} // namespace A
template <> struct A::S<int> {
  int n = k;
};
int main() {
  A::S<int> s;
  return s.n;
}
