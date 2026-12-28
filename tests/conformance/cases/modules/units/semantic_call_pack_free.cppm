export module semantic_call_pack_free;
template<class... V> int sizes() { return (sizeof(V) + ... + 33); }
export template<class... U> int eval(U...) { return sizes<U...>(); }
