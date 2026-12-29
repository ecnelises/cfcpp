/* cf-test
purpose = "Preserve the explicit spelling of the current specialization."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U> friend int f(X<T>, U) { return sizeof(T); }
};
int main() { return f(X<int>{}, 0) + f(X<double>{}, 0) + 30; }
