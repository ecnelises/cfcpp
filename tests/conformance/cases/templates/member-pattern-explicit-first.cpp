/* cf-test
purpose = "Keep the explicit specialization when adding the primary member body."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<> struct X<int>::S {
  int n = 42;
};
template<class T> struct X<T>::S {
  T n;
};
int main() {
  X<int>::S s;
  X<char>::S t{0};
  return s.n + t.n;
}
