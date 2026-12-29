/* cf-test
purpose = "Define a member class in the namespace containing the primary template."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  T n;
};
} // namespace N
int main() {
  N::X<int>::S s{42};
  return s.n;
}
