/* cf-test
purpose = "Apply const to a substituted pointer type."
clauses = ["temp.deduct.partial", "dcl.ptr"]
mode = "run"
result = 42
*/
template<class A, class B = A *, class C = const B> struct Box {};
template<class T> int pick(Box<T, T *, T *const>) { return 1; }
template<class T>
  requires(sizeof(T) > 0)
int pick(Box<T>) {
  return 42;
}
int main() { return pick(Box<int>{}); }
