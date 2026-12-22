/* cf-test
purpose = "Parameter renaming preserves the atomic constraint from the named concept"
clauses = ["temp.constr.normal","temp.constr.order"]
mode = "run"
result = 42
*/
template <class T>
concept Always = true;
template <class T>
  requires Always<T>
int f(T) {
  return 1;
}
template <class U>
  requires Always<U> && (sizeof(U) > 0)
int f(U) {
  return 42;
}
int main() { return f(9); }
