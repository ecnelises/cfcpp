/* cf-test
purpose = "Match dependent template-ids with and without an elaborated key."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> struct X {
  T n;
};
template<class T> struct X<T> f(T);
template<class T> X<T> f(T x) { return {x}; }
int main() { return f(42).n; }
