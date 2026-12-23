/* cf-test
purpose = "Instantiate a static member accessed through a class object."
clauses = ["temp.static","class.static.data"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static int n;
};
template <class T> int X<T>::n = 42;
int main() {
  X<int> x;
  return x.n;
}
