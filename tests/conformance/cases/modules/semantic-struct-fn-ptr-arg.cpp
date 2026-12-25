/* cf-test
purpose = "Preserve function pointers (including overloaded functions, arrays, nested structs with object pointers, and nullptr) inside structural class template arguments across semantic module interfaces."
clauses = ["temp.arg.nontype", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_struct_fn_ptr_arg.cppm"]
*/
#include <type_traits>
import semantic_struct_fn_ptr_arg;

template <Dispatch D> int eval(Holder<D>) {
  int a = D.over(5);           // 15
  int b = D.table[0](0);       // 10
  int c = D.table[1](5);       // 10
  int d = D.inner.fn(2);       // 4
  int e = *D.inner.data;       // 2
  int f = D.none ? 0 : 1;      // 1
  return a + b + c + d + e + f; // 42
}

static_assert(std::is_same_v<
              Picked,
              Holder<Dispatch{&pick, {&pick, &twice}, Entry{&twice, &base_val},
                              nullptr}>>);
static_assert(!std::is_same_v<Picked, NullOnly>);

int main() {
  Picked p{};
  if (p.tag != 1)
    return 1;
  return eval(p);
}
