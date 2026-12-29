/* cf-test
purpose = "Define a nested class outside the enclosing class template."
clauses = ["temp.mem.class", "class.nest"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  T n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
