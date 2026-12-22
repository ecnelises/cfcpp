/* cf-test
purpose = "Every disjunctive clause must subsume every conjunctive clause"
clauses = ["temp.constr.order"]
mode = "run"
result = 42
*/
template <class T>
concept A = true;
template <class T>
concept B = true;
template <class T>
concept C = true;
template <class T>
  requires(A<T> || B<T>) && (A<T> || C<T>)
int f(T) {
  return 1;
}
template <class T>
  requires A<T> && B<T>
int f(T) {
  return 42;
}
int main() { return f(9); }
