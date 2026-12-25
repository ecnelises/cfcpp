/* cf-test
purpose = "Round-trip function types, noexcept/variadic function pointers, function-pointer fields, and null function-pointer constants through semantic module interfaces."
clauses = ["module.interface", "dcl.fct"]
mode = "run"
result = 42
units = ["units/semantic_fn_types.cppm"]
*/
import semantic_fn_types;

int double_it(int x) { return x * 2; }

int main() {
  if (null_cb != nullptr)
    return 1;
  if (!is_null_var(nullptr) || !is_same_nothrow(nullptr))
    return 2;
  BinOp *op = select_op(true);
  if (op(10, 12) != 22)
    return 3;
  Dispatch d = make_dispatch();
  if (run_dispatch(d, 18) != 20)
    return 4;
  return apply(&double_it, 21);
}
