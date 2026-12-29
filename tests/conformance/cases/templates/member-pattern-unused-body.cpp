/* cf-test
purpose = "Allow a pointer even if the nested body would fail substitution."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  typename T::tag t;
};
int main() {
  X<int>::S *s = nullptr;
  return s ? 1 : 42;
}
