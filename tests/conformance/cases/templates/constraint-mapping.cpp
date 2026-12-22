/* cf-test
purpose = "Nested concepts compose parameter mappings when the argument order changes"
clauses = ["temp.constr.normal","temp.constr.order"]
mode = "run"
result = 42
*/
template <class T>
concept A = sizeof(T) > 0;
template <class T, class U>
concept Both = A<U> && A<T>;
template <class T, class U>
  requires A<T>
int f(T, U) {
  return 1;
}
template <class X, class Y>
  requires Both<Y, X>
int f(X, Y) {
  return 42;
}
int main() { return f(9, 9); }
