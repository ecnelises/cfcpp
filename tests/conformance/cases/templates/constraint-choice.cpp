/* cf-test
purpose = "One atomic concept subsumes a disjunction containing that concept"
clauses = ["temp.constr.order"]
mode = "run"
result = 42
*/
template <class T>
concept A = sizeof(T) == 4;
template <class T>
concept B = sizeof(T) > 0;
template <class T>
  requires(A<T> || B<T>)
int f(T) {
  return 1;
}
template <class T>
  requires A<T>
int f(T) {
  return 42;
}
int main() { return f(9); }
