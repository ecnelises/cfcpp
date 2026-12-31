/* cf-test
purpose = "Resolve template names in the namespace of the default argument."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
namespace A {
template<class> struct W {};
template<class X, class Y = W<X>> struct Box {};
} // namespace A
template<class> struct W {};
template<class T> int pick(A::Box<T, A::W<T>>) { return 1; }
template<class T>
  requires(sizeof(T) > 0)
int pick(A::Box<T>) {
  return 42;
}
int main() { return pick(A::Box<int>{}); }
