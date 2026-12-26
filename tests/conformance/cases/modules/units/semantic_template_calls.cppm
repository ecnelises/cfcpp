export module semantic_template_calls;

export template <class T> constexpr T dbl(T x) { return x + x; }

export template <class T> constexpr T quad(T x) { return dbl(x) + dbl(x); }

export template <class T, int K> constexpr T scale_add(T x) {
  return x * K + 1;
}

export template <class T> constexpr T explicit_call(int x) {
  return scale_add<T, 3>(static_cast<T>(x));
}

export template <class T>
constexpr T pick(T x)
  requires(sizeof(T) >= 4)
{
  return x + 10;
}

export template <class T>
constexpr T pick(T x)
  requires(sizeof(T) < 4)
{
  return x + 1;
}

export template <class T> constexpr T dispatch(T x) { return pick(x); }

export template <class T> struct Calc {
  T v;
  constexpr T twice() const { return dbl(v); }
  constexpr T boosted() const { return scale_add<T, 2>(v); }
};
