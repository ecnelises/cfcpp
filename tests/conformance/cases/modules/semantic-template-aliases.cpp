/* cf-test
purpose = "Preserve nested type aliases (including dependent arrays, pointers, access control, and CTAD) inside semantic class templates."
clauses = ["temp.class", "dcl.typedef", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_aliases.cppm"]
*/
import semantic_template_aliases;

template <class A, class B> constexpr bool same_type = false;
template <class A> constexpr bool same_type<A, A> = true;

static_assert(same_type<Container<int, 3>::value_type, int>);
static_assert(same_type<Container<int, 3>::pointer, int *>);
static_assert(same_type<Container<int, 3>::array_type, int[3]>);
static_assert(same_type<SecretAlias<int>::public_t, const int &>);

constexpr Container<int> c{{20, 22}};
static_assert(c.data[0] + c.data[1] == 42);

constexpr Box b{42};
static_assert(same_type<decltype(b)::value_type, int>);
static_assert(b.v == 42);

int main() {
  Container<int> rc{{20, 22}};
  Box rb{42};
  SecretAlias<int>::public_t ref = rb.v;
  if (rc.data[0] + rc.data[1] != 42)
    return 1;
  return ref;
}
