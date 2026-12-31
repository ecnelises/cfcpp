export module semantic_block_lambda;

export template<class T> constexpr int capture_type(T x) {
  using Element = decltype(x);
  auto make = [](char a) {
    Element result{1234};
    return int(result) - 1192 + a;
  };
  return make(0);
}
export template<class T> constexpr int update(T x) {
  using Ref = decltype((x));
  auto change = [&x]() {
    Ref target = x;
    target += 2;
    return target;
  };
  return change();
}
export template<class T> constexpr int nested(T x) {
  using Value = T;
  auto outer = [](Value v) {
    using Local = decltype(v);
    auto inner = []<class U>(U arg) {
      Local number(arg);
      return number + 2;
    };
    return inner(v);
  };
  return outer(x);
}
export template<class T> constexpr int hide(T x) {
  using A = long;
  auto f = []<class A>(A arg) { return int(sizeof(A)) + arg; };
  return f(x);
}
