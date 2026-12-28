/* cf-test
purpose = "Exception specifications of virtual destructors in abstract specializations follow the selected virtual base."
clauses = ["except.spec", "class.dtor", "class.mi", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct Bomb {
  ~Bomb() noexcept(false) {}
};
template<class T> struct Api : virtual T {
  virtual int id() const = 0;
  virtual ~Api() = default;
};
struct Good {};
template<class T> constexpr bool quiet(Api<T> *p) {
  return noexcept(p->~Api());
}
static_assert(quiet<Good>(nullptr));
static_assert(!quiet<Bomb>(nullptr));
int main() { return 42; }
