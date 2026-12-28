/* cf-test
purpose = "Distinguish an inaccessible template, a field, and an ordinary function in a requirement."
clauses = ["temp.names", "expr.ref", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T>
concept Readable = requires(T &x) { x.template read<int>(); };
struct A {
  template<class U> int read();
};
struct B {
  int read();
};
struct C {
  int read;
};
class D {
  template<class U> int read();
};
struct E {
  template<int N> int read();
};
static_assert(Readable<A> && !Readable<B> && !Readable<C> && !Readable<D> &&
              !Readable<E>);
int main() { return 42; }
