export module semantic_call_pack_free_empty;
template<class... Ts> int sum() { return sizeof...(Ts) + 42; }
int sum() { return 1; }
export template<class... U> int eval(U...) { return sum<U...>(); }
