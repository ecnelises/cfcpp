/* cf-test
purpose = "Form the destructor template-id after substituting a potentially throwing base."
clauses = ["expr.prim.id.dtor", "temp.dep", "except.spec"]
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
  return noexcept(p->~Api<T>());
}
static_assert(quiet<Good>(nullptr));
static_assert(!quiet<Bomb>(nullptr));
int main() { return 42; }
