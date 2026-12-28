export module semantic_lookup_empty;
template<class T> int pick(T) { return 0; }
export template<class T> int run(T x) { return pick<>(x); }
