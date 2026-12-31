/* cf-test
purpose = "Preserve alias lookup in a namespace with a competing global declaration."
clauses = ["temp.deduct.partial", "temp.alias"]
mode = "run"
result = 42
*/
namespace A {
template<class> struct W {};
template<class T> using P = W<T *>;
template<class X, class Y = P<X>> struct Box {};
} // namespace A
template<class> struct W {};
template<class T> int pick(A::Box<T, A::W<T *>>) { return 1; }
template<class T>
  requires(sizeof(T) > 0)
int pick(A::Box<T>) {
  return 42;
}
int main() { return pick(A::Box<int>{}); }
