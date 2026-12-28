export module semantic_selected_auto;
template<auto V> int val() { return int(sizeof(V)) + int(V); }
export inline int pick() { return val<34LL>(); }
