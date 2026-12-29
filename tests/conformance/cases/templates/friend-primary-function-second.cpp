/* cf-test
purpose = "Find the inline definition through a later befriending class."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct X {
  template<class U> friend int f(U) { return 42; }
};
struct Y {
  template<class T> friend int f(T);
};
int main() { return f(Y{}); }
