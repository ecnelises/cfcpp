/* cf-test
purpose = "Rebind the outer type while matching the inner pointer pattern."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class> static constexpr int n = 0;
};
template<class T> template<class U> constexpr int A<T>::n<U *> = sizeof(T) + 38;
int main() { return A<int>::n<int *>; }
