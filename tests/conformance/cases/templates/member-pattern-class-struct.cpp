/* cf-test
purpose = "Match a class declaration and a struct definition of the same type."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> class S f(T);
struct S {
  int n;
};
template<class T> struct S f(T v) { return {v}; }
int main() { return f(42).n; }
