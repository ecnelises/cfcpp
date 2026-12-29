/* cf-test
purpose = "Require the complete class layout in a previously requested body."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> int f(T);
int prior() { return f(2); }
struct X {
  template<class V> friend int f(V) { return sizeof(X) + 38; }
  int i;
};
int main() { return prior(); }
