export module semantic_lookup_late;
inline int pick(long) { return 42; }
export template<class T> int run(T x) { return pick(x); }
inline int pick(int) { return 0; }
