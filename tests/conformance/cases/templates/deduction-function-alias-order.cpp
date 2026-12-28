/* cf-test
purpose = "Preserve references to free and member function pointer aliases during partial ordering and reject the opposite exception conversion in a call."
clauses = ["temp.deduct.partial", "temp.deduct.type", "temp.alias", "conv.fctptr"]
mode = "run"
result = 42
*/
int read(int n) { return n; }
struct Item { int get(int n) const { return n; } };
template<class R> using Pointer = R (*)(int);
template<class R> using Method = R (Item::*)(int) const;
template<class R> using Safe = R (*)(int) noexcept;

template<class T> int pick(T &) { return 0; }
template<class T> int pick(Pointer<T> &f) { return f(21); }
template<class T> int pick(Method<T> &f) { return (Item{}.*f)(21); }
template<class T> int require_safe(Safe<T>) { return 1; }
int require_safe(...) { return 0; }
template<class T> int by_ref(const Pointer<T> &);
template<class F> concept Deduced = requires(F &fn) { by_ref(fn); };
static_assert(Deduced<Pointer<int>>);
static_assert(!Deduced<decltype(read)>);

int main() {
  auto f = &read;
  auto g = &Item::get;
  if (require_safe(f))
    return 1;
  return pick(f) + pick(g);
}
