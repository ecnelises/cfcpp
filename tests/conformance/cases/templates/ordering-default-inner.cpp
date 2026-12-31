/* cf-test
purpose = "Complete a default argument that omits a nested default."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class> struct W {};
template<class A, class B = A> struct Pair {};
template<class X, class Y = Pair<W<X>>> struct Box {};
template<class T> int pick(Box<T, Pair<W<T>, W<T>>>) { return 1; }
template<class T>
  requires(sizeof(T) > 0)
int pick(Box<T>) {
  return 42;
}
int main() { return pick(Box<int>{}); }
