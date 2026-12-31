/* cf-test
purpose = "Follow four levels of nested template defaults before comparing constraints."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class> struct W {};
template<class A, class B = W<A>, class C = W<B>, class D = W<C>,
         class E = W<D>>
struct Box {};
template<class T> int pick(Box<T, W<T>, W<W<T>>, W<W<W<T>>>, W<W<W<W<T>>>>>) {
  return 1;
}
template<class T>
  requires(sizeof(T) > 0)
int pick(Box<T>) {
  return 42;
}
int main() { return pick(Box<int>{}); }
