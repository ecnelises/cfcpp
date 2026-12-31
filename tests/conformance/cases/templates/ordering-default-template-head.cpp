/* cf-test
purpose = "Substitute a default template into a dependent type argument."
clauses = ["temp.deduct.partial", "temp.arg.template"]
mode = "run"
result = 42
*/
template<class> struct W {};
template<class A, template<class> class B = W, class C = B<A>> struct Box {};
template<class T> int pick(Box<T, W, W<T>>) { return 1; }
template<class T>
  requires(sizeof(T) > 0)
int pick(Box<T>) {
  return 42;
}
int main() { return pick(Box<int>{}); }
