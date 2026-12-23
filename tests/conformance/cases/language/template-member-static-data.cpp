/* cf-test
purpose = "Define a static data member of a class template at namespace scope."
clauses = ["temp.static","class.static.data"]
mode = "run"
result = 42
*/
template <class T> struct S {
  static int x;
};
template <class T> int S<T>::x = 42;
int main() { return S<char>::x; }
