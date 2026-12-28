export module semantic_lookup_friend;
inline int pick(long) { return 0; }
export template<class T> int run(T x) { return pick(x); }
