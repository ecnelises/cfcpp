/* cf-test
purpose = "Declare then define explicit specializations of both the constructor and dereference operator of a nested class."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct B {
    B(int);
    int operator*();
  };
};
template<class T> A<T>::B::B(int) {}
template<class T> int A<T>::B::operator*() { return 2; }
template<> A<int>::B::B(int);
template<> int A<int>::B::operator*();
template<> A<int>::B::B(int) {}
template<> int A<int>::B::operator*() { return 42; }
int main() {
  A<int>::B x(0);
  return *x;
}
