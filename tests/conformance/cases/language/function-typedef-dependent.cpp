/* cf-test
purpose = "Deduce through an argument next to a dependent function pointer."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
template<class T> struct Meta {
  typedef T F(T);
};
int add(int x) { return x + 1; }
template<class T> int apply(typename Meta<T>::F *f, T x) { return f(x); }
int main() { return apply(add, 41); }
