/* cf-test
purpose = "Check access before use of a private static data member."
clauses = ["temp.static","class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template <class T> class X {
  static int n;
};
template <class T> int X<T>::n = 42;
int main() { return X<int>::n; } // cf-fail
