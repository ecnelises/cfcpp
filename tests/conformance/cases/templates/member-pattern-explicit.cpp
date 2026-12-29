/* cf-test
purpose = "Prefer an explicit specialization of the member class."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  T n;
};
template<> struct X<int>::S {
  int n = 42;
};
int main() {
  X<int>::S s;
  return s.n;
}
