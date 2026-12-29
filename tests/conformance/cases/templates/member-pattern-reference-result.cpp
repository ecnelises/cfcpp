/* cf-test
purpose = "Match a reference result under a renamed template parameter."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> struct S &f(T &);
struct S {
  int n;
};
template<class U> S &f(U &v) { return v; }
int main() {
  S s{42};
  return f(s).n;
}
