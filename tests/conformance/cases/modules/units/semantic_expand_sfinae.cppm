export module semantic_expand_sfinae;
export template<class... Ts> struct List {
  static constexpr int size = sizeof...(Ts);
};
export template<class... Us> using Pointers = List<Us *...>;
export template<class... T>
concept Has = requires { typename Pointers<T...>; };
