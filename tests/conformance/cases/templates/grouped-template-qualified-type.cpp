/* cf-test
purpose = "Preserve a dependent nested type before the name."
clauses = ["dcl.meaning", "temp.res"]
mode = "run"
result = 42
*/
template<class T> struct X {
  using type = T;
};
template<class T> typename X<T>::type(f)(T x) { return x; }
int main() { return f(42); }
