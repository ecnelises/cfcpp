/* cf-test
purpose = "Compare constraints after expanding the constrained overload."
clauses = ["temp.deduct.partial", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class T> int pick(Box<T, T, T *>) { return 1; }
template<class T>
  requires(sizeof(T) > 0)
int pick(Box<T>) {
  return 42;
}
int main() { return pick(Box<int>{}); }
