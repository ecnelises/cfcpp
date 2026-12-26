export module semantic_fold;

export template <class T> concept Wide = sizeof(T) >= 4;

export template <int... Ns> inline constexpr int sum_v = (0 + ... + Ns);
export template <int... Ns> inline constexpr int diff_left_v = (... - Ns);
export template <int... Ns> inline constexpr int diff_right_v = (Ns - ...);
export template <class... Ts>
inline constexpr unsigned long total_size_v = (0ul + ... + sizeof(Ts));

export template <class... Ts> concept AllWide = (Wide<Ts> && ...);

export template <int... Ns> constexpr int weighted_sum(int scale) {
  return (0 + ... + (Ns * scale));
}

export template <class... Ts> struct PackStats {
  static constexpr bool all_wide = (Wide<Ts> && ...);
  static constexpr bool any_wide = (Wide<Ts> || ...);
};
