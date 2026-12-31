/* cf-test
purpose = "Accumulate qualifiers applied by successive defaults."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class A, class B = const A, class C = volatile B> struct Box {};
template<class T> int pick(Box<T, const T, const volatile T>) { return 1; }
template<class T>
  requires(sizeof(T) > 0)
int pick(Box<T>) {
  return 42;
}
int main() { return pick(Box<int>{}); }
