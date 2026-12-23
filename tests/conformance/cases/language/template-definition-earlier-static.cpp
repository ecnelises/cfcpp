/* cf-test
purpose = "Initialize an inline member by reading a preceding non-inline member."
clauses = ["class.static.data","temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static T first;
  inline static T second = first;
};
template <class T> T X<T>::first = 42;
int main() { return X<int>::second; }
