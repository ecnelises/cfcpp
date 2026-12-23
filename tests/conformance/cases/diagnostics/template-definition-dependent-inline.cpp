/* cf-test
purpose = "Check an inline static initializer when the object is used."
clauses = ["temp.inst","class.static.data"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> struct X {
  inline static int n = T::bad; // cf-fail
};
int main() { return X<int>::n; }
