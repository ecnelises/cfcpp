/* cf-test
purpose = "Read a static member from an inline class member."
clauses = ["temp.static","class.static.data"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static int number;
  static int get() { return number; }
};
template <class T> int X<T>::number = 42;
int main() { return X<char>::get(); }
