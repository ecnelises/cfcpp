/* cf-test
purpose = "Preserve equivalent constraints when expanding a dependent alias."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> using I = T;
template<class T>
  requires(sizeof(T) > 1)
int f(I<T>);
template<class U>
  requires(sizeof(U) > 1)
int f(U x) {
  return x;
}
int main() { return f(42); }
