/* cf-test
purpose = "Supply defaults in a nondependent elaborated template-id."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T = int> struct X {
  T n;
};
template<class T> struct X<> f(T);
template<class T> X<int> f(T x) { return {x}; }
int main() { return f(42).n; }
