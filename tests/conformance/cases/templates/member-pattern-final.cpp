/* cf-test
purpose = "Apply the final specifier on a separately defined nested class."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S final {
  T n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
