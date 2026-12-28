/* cf-test
purpose = "Keep static and dynamic type descriptors equivalent across constant relocations, construction and runtime names."
clauses = ["expr.typeid", "type.info", "expr.const", "basic.start.static"]
mode = "run"
result = 42
*/
#include <typeinfo>
struct Left { virtual constexpr int f() const { return 1; } };
struct Right { virtual constexpr int g() const { return 2; } };
template<class T> struct Derived : Left, Right {
  constexpr int g() const override { return 42; }
};
using Item = Derived<int>;
constexpr Item obj;
constexpr const Right &view = obj;
constinit const std::type_info *fixed = &typeid(Item);
constinit const std::type_info *observed = &typeid(view);
#if __cplusplus >= 202302L
static_assert(typeid(view) == typeid(Item));
static_assert(typeid(view) != typeid(Derived<unsigned>));
#endif
int check(const Right &r) {
  const auto &id = typeid(r);
  if (id != *fixed || *observed != id || id == typeid(Right)) return 1;
  if (id.before(*fixed) || observed->before(id)) return 2;
  if (id.hash_code() != observed->hash_code()) return 3;
  if (!id.name() || !id.name()[0]) return 4;
  if (id == typeid(Derived<unsigned>)) return 5;
  auto p = dynamic_cast<const Item *>(&r);
  if (p != &obj || dynamic_cast<const Left *>(&r) != p) return 6;
  if (&static_cast<const Item &>(r) != p || static_cast<const Item &>(r).f() != 1)
    return 7;
  return r.g();
}
int main() { return check(view); }
