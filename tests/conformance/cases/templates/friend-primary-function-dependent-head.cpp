/* cf-test
purpose = "Associate a constrained friend definition with the matching class."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U>
    requires(sizeof(T) > 1)
  friend int f(U) {
    return 42;
  }
};
int main() {
  X<char> a;
  return f(X<int>{});
}
