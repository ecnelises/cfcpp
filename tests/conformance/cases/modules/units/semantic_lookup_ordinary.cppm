export module semantic_lookup_ordinary;
export inline int pick(long) { return 20; }
export template<class T> int run(T x) { return pick(x); }
