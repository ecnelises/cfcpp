/* cf-test
purpose = "Preserve atomic constraint identity through a nontrivial reverse permutation."
clauses = ["temp.func.order", "temp.constr.order", "over.match.oper"]
mode = "run"
result = 42
*/
template <class T>
concept Wide = sizeof(T) >= 2;
template <class T, class U> struct Pair {};
template <class T, Wide U, class V> bool operator==(Pair<T, U>, V) {
  return false;
}
template <Wide A, class B, Wide C> bool operator==(A, Pair<B, C>) {
  return true;
}
int main() { return Pair<double, long>{} == 42 ? 42 : 1; }
