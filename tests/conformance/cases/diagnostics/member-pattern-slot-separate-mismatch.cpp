/* cf-test
purpose = "Preserve the slot of a separately defined nested member."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  struct P;
};
template<class X, class Y> struct Box<X, Y>::P {
  template<class U> X get(U);
};
template<class X, class Y> template<class V> Y Box<X, Y>::P::get(V v) { // cf-fail
  return v;
}
Box<int, int>::P b;
int main() { return 42; }
