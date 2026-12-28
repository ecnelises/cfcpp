export module semantic_lookup_explicit_type;
template<class U, class T> int pick(T) { return 0; }
export template<class T> int run(T x) { return pick<int>(x); }
