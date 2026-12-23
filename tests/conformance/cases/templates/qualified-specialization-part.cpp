/* cf-test
purpose = "Resolve a class partial specialization from an enclosing namespace"
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
namespace N {
namespace A {
template <class T> struct S {
  int x = 0;
};
constexpr int k = 42;
} // namespace A
template <class T> struct A::S<T *> {
  int x = k;
};
} // namespace N
int main() {
  N::A::S<int *> s;
  return s.x;
}
