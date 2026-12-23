/* cf-test
purpose = "Read private static data from a member template with both definitions outside the class."
clauses = ["temp.mem","temp.static","class.access"]
mode = "run"
result = 42
*/
template <class T> class X {
  static T n;

public:
  template <class U> static U f();
};
template <class T> T X<T>::n = 42;
template <class T> template <class U> U X<T>::f() { return n; }
int main() { return X<int>::f<int>(); }
