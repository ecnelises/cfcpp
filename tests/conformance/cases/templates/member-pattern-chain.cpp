/* cf-test
purpose = "Follow two out-of-line class definitions in sequence."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct A;
};
template<class T> struct X<T>::A {
  struct S;
};
template<class T> struct X<T>::A::S {
  T n;
};
int main() {
  X<int>::A::S s{42};
  return s.n;
}
