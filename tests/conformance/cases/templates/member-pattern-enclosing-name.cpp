/* cf-test
purpose = "Refer to the injected outer class name inside the nested body."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
  T n;
};
template<class U> struct X<U>::S {
  X *outer;
};
int main() {
  X<int> x{42};
  X<int>::S s{&x};
  return s.outer->n;
}
