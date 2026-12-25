export module semantic_pack_alias;

export template <class... Ts> using AlwaysInt = int;
export template <class T, class... Rest> using First = T;
export template <class... Ts> using TypeCount = char[sizeof...(Ts) + 1];
export template <int... Ns> using ValueCount = char[sizeof...(Ns) + 1];
