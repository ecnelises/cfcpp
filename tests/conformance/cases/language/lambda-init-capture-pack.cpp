/* cf-test
purpose = "Support C++20 pack expansions in lambda init-captures by value, reference, direct-init, and brace-init, including empty packs and generic lambdas."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template <class... Ts> constexpr int sum_copy(Ts... xs) {
  auto f = [... ys = xs]() { return (ys + ... + 0); };
  return f();
}

template <class... Ts> constexpr int sum_expr(Ts... xs) {
  auto f = [... ys = xs + 1]() {
    return (ys + ... + 0) + static_cast<int>(sizeof...(ys));
  };
  return f();
}

template <class... Ts> constexpr int sum_direct(Ts... xs) {
  auto f = [... ys(xs)]() { return (ys + ... + 0); };
  return f();
}

template <class... Ts> constexpr int sum_braced(Ts... xs) {
  auto f = [... ys{xs}]() { return (ys + ... + 0); };
  return f();
}

template <class... Ts> int bump_ref(Ts &...xs) {
  auto f = [&... ys = xs]() { ((ys += 1), ...); };
  f();
  return (xs + ... + 0);
}

template <class... Ts> constexpr int sum_generic(Ts... xs) {
  auto f = [... ys = xs](auto extra) { return (ys + ... + 0) + extra; };
  return f(2);
}

#if __cplusplus >= 202600L
template <class... Ts> constexpr int pick_second(Ts... xs) {
  auto f = [... ys = xs]() { return ys...[1]; };
  return f();
}
static_assert(pick_second(1, 42, 3) == 42);
#endif

static_assert(sum_copy() == 0);
static_assert(sum_copy(10, 12, 20) == 42);
static_assert(sum_expr(10, 10, 16) == 42);
static_assert(sum_direct(20, 22) == 42);
static_assert(sum_braced(15, 27) == 42);
static_assert(sum_generic(18, 22) == 42);

int main() {
  int a = 19, b = 21;
  if (bump_ref(a, b) != 42 || a != 20 || b != 22)
    return 1;
  if (sum_copy() != 0 || sum_generic(10, 30) != 42)
    return 2;
  return sum_copy(10, 12, 20);
}
