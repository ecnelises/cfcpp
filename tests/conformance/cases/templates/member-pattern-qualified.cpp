/* cf-test
purpose = "Define a member class from the enclosing global namespace."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X {
  struct S;
};
} // namespace N
template<class T> struct N::X<T>::S {
  T n;
};
int main() {
  N::X<int>::S s{42};
  return s.n;
}
