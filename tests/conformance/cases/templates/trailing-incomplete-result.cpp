/* cf-test
purpose = "Declaring a trailing result in a template must not require completion of its enclosing context"
clauses = ["temp.inst", "dcl.fct"]
mode = "run"
result = 42
*/
struct Context;
template<class T> struct Value { using Kind = typename T::Kind; Kind n; };
template<class T> struct Arg { Value<T> item; };
template<class T> struct Set {
  const Arg<T>* p;
  using A = Arg<T>;
  auto get(int i) -> A { return p[i]; }
};
using Args = Set<Context>;
struct Context {
  Args args;
  using Kind = int;
  auto read() -> Arg<Context> { return args.get(0); }
};
int main() {
  Arg<Context> a{{42}};
  Context c{{&a}};
  return c.read().item.n;
}
