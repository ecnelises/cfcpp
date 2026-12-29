/* cf-test
purpose = "Use an early pointer after the nested definition becomes available."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
X<int>::S *p;
template<class T> struct X<T>::S {
  T n;
};
int main() {
  X<int>::S s{42};
  p = &s;
  return p->n;
}
