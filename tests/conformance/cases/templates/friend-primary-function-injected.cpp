/* cf-test
purpose = "Distinguish definitions by the injected class type."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U> friend int f(X, U) { return sizeof(T); }
};
int main() { return f(X<int>{}, 0) + f(X<double>{}, 0) + 30; }
