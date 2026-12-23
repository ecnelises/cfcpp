/* cf-test
purpose = "Do not use constraints to prefer a reversed template with an undeduced parameter."
clauses = ["temp.func.order", "temp.constr.order", "over.match.oper"]
mode = "run"
result = 42
*/
template <class T> struct A {};
template <class T, class U = int> bool operator==(A<T>, int) { return true; }
template <class T, class U = int>
  requires(sizeof(T) > 0)
bool operator==(int, A<T>) {
  return false;
}
int main() { return A<double>{} == 1 ? 42 : 0; }
