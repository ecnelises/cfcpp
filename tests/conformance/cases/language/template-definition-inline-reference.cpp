/* cf-test
purpose = "Bind an inline static reference to a namespace variable."
clauses = ["temp.static","dcl.init.ref"]
mode = "run"
result = 42
*/
int n = 42;
template <class T> struct X {
  inline static T &ref = n;
};
int main() { return X<int>::ref; }
