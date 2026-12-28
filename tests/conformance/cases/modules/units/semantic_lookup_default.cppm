export module semantic_lookup_default;
inline int pick(int n, int m = 20) { return n + m; }
export template<class T> int run(T x) { return pick(x); }
