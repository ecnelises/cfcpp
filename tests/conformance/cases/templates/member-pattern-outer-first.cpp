/* cf-test
purpose = "Instantiate the outer class before defining its nested class."
clauses = ["temp.inst", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
X<int> x;
template<class T> struct X<T>::S {
  T n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
