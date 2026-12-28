export module semantic_lookup_overload;
inline int pick(long) { return 20; }
inline int pick(double) { return 1; }
export template<class T> int run(T x) { return pick(x); }
