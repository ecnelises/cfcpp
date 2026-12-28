export module semantic_call_pack_free_sizes;
template<int... Ns> int sum() { return (Ns + ... + 35); }
export template<class... U> int eval(U... u) { return sum<sizeof(u)...>(); }
