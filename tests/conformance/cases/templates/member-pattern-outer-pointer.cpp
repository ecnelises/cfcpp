/* cf-test
purpose = "Reference the primary through a pointer before the nested definition."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
X<int> *p;
template<class T> struct X<T>::S {
  T n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
