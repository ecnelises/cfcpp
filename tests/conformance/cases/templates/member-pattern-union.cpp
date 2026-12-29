/* cf-test
purpose = "Define a member union using its original class key."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X {
  union S;
};
template<class T> union X<T>::S {
  T n;
  int i;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
