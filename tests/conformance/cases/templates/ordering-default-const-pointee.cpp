/* cf-test
purpose = "Preserve pointee qualification through a pointer default."
clauses = ["temp.deduct.partial", "dcl.ptr"]
mode = "run"
result = 42
*/
template<class A, class B = const A, class C = B *> struct Box {};
template<class T> int pick(Box<T, const T, const T *>) { return 1; }
template<class T>
  requires(sizeof(T) > 0)
int pick(Box<T>) {
  return 42;
}
int main() { return pick(Box<int>{}); }
