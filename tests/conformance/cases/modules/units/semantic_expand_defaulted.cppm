export module semantic_expand_defaulted;
export template<class T = int, class... Us> struct Tuple {
  static constexpr int size = sizeof...(Us);
  T first;
};
export template<class... Us> using Prefix = Tuple<char, Us *...>;
export template<class T> using Empty = Tuple<>;
