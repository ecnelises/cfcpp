/* cf-test
purpose = "Round-trip constexpr function pointers (including overloaded functions, inline constexpr variables, structs, and arrays) through semantic module interfaces."
clauses = ["module.interface", "expr.const"]
mode = "run"
result = 42
units = ["units/semantic_fn_ptr_const.cppm"]
*/
import semantic_fn_ptr_const;

static_assert(inc_ptr == &inc);
static_assert(inline_inc == &inc);
static_assert(ops.a == &inc && ops.b == &add);
static_assert(fns[0] == &inc && fns[1] == &dbl);
static_assert(pick_long == static_cast<int (*)(long)>(&pick));

int main() {
  return inc_ptr(4) + inline_inc(3) + ops.a(5) + fns[0](2) + fns[1](4) +
         ops.b(3, 4) + pick_long(7L);
}
