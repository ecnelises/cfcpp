export module semantic_template_packs;

export template <class... Ts, class U>
constexpr int with_prefix(U base, Ts... xs) {
  return base + (0 + ... + xs);
}

export template <class... Ts, class U = short>
constexpr int with_weight(Ts... xs) {
  return sizeof(U) + (0 + ... + xs);
}

export template <int... Ns, int N = 40> constexpr int increment() {
  return N + (0 + ... + Ns);
}

export template <class... Ts, class U>
constexpr int with_suffix(Ts... xs, U end) {
  return end + (0 + ... + xs);
}

export template <class... Ts>
constexpr int count_before(Ts... xs, int end = 42) {
  return static_cast<int>(sizeof...(xs)) + end;
}

export template <class... A, class... B>
constexpr int combine(A... left, int middle, B... right) {
  return (0 + ... + left) + middle - (0 + ... + right);
}

export template <class... A, class... B>
constexpr int lengths(A... left, int middle, B... right)
  requires(sizeof...(left) != sizeof...(right))
{
  return static_cast<int>(sizeof...(left) * 10 + sizeof...(right)) + middle;
}

export template <class T, class Bias = short> struct Accumulator {
  template <class... Ts, class U = T> constexpr int score(Ts... xs) const {
    return sizeof(U) + (0 + ... + xs);
  }
  template <class... Ts, class U>
  constexpr int weighted(int start, const Ts &...xs, U end) const {
    return start + (0 + ... + xs) + end * sizeof(Bias);
  }
};

#if __cpp_pack_indexing >= 202311L
export template <class... Ts, class U>
constexpr int indexed(Ts... xs, U end)
  requires(sizeof...(xs) > 0)
{
  return xs...[sizeof...(xs) - 1] + end;
}

export template <class... A, class... B>
constexpr int endpoints(A... left, int middle, B... right) {
  return left...[0] + middle + right...[sizeof...(right) - 1];
}
#endif
