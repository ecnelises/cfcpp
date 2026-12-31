/* cf-test
purpose = "Perform lookup in the class namespace when defining the member outside it."
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n = 42;
};
int get(X x) { return x.n; }
} // namespace N
namespace P {
template<class T> struct A {
  int f(T, int);
};
} // namespace P
namespace P {
int get(int i) { return i; }
} // namespace P
template<class T> int P::A<T>::f(T t, int n) { return get(n); }
int main() { return P::A<N::X>{}.f({}, 42); }
