export module semantic_selected_enum;
enum class Rank { top = 42 };
template<Rank V> int get() { return int(V); }
export inline int pick() { return get<Rank::top>(); }
