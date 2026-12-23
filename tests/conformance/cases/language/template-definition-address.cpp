/* cf-test
purpose = "Instantiate a static data definition when its address is taken."
clauses = ["temp.static","temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static int n;
};
template <class T> int X<T>::n = 42;
int main() {
  auto p = &X<int>::n;
  return *p;
}
