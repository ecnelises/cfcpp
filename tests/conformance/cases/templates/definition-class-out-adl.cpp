/* cf-test
purpose = "Find the associated namespace of a dependent operand."
clauses = ["temp.res", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(X x) { return x.n; }
} // namespace N
template<class T> struct A {
  int f(T, int);
  int z = 42;
};
template<class T> int A<T>::f(T t, int n) { return get(t); }
int main() { return A<N::X>{}.f({}, 42); }
