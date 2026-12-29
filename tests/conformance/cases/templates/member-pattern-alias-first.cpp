/* cf-test
purpose = "Complete a nested specialization previously named through a type alias."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
using S = X<int>::S;
template<class T> struct X<T>::S {
  T n;
};
int main() {
  S s{42};
  return s.n;
}
