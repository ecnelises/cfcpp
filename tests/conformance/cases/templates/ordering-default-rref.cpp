/* cf-test
purpose = "Collapse an lvalue reference to an rvalue reference."
clauses = ["temp.deduct.partial", "dcl.ref"]
mode = "run"
result = 42
*/
template<class A, class B = A &&, class C = B &> struct Box {};
template<class T> int pick(Box<T, T &&, T &>) { return 1; }
template<class T>
  requires(sizeof(T) > 0)
int pick(Box<T>) {
  return 42;
}
int main() { return pick(Box<int>{}); }
