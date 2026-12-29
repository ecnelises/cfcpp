/* cf-test
purpose = "Preserve different dependent owners of same-spelling type members."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> struct X {
  using type = T;
};
template<class T> struct Y {
  using type = T;
};
template<class T> int f(typename X<T>::type) { return 42; }
template<class T> int f(typename Y<T>::type) { return 1; }
int main() { return 42; }
