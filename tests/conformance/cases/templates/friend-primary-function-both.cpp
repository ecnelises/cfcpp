/* cf-test
purpose = "Associate a hidden primary with every declaring class."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct X {
  template<class T> friend int f(T);
};
struct Y {
  template<class T> friend int f(T);
};
int main() { return f(X{}) + f(Y{}); }
template<class T> int f(T) { return 21; }
