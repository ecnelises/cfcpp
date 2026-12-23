/* cf-test
purpose = "Match a member definition written inside the enclosing namespace."
clauses = ["temp.mem.func","namespace.def"]
mode = "run"
result = 42
*/
namespace A {
template <class T> struct X {
  T n;
  T add(T);
};
template <class U> U X<U>::add(U x) { return n + x; }
} // namespace A
int main() { return A::X<int>{20}.add(22); }
