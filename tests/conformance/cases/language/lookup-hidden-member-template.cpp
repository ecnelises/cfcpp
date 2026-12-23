/* cf-test
purpose = "Use a member function template hiding another template name."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class> struct name {};
struct C {
  template <class T> T name(T x) { return x; }
  int f(int v) { return name(v); }
};
int main() { return C{}.f(42); }
