/* cf-test
purpose = "Match an elaborated result to an earlier simple type name."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
template<class T> S f(T);
template<class T> struct S f(T v) { return {v}; }
int main() { return f(42).n; }
