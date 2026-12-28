export module semantic_ordinary_plain;
export template<class T> T select(T x) { return x + 1; }
export template<class T> inline T chain(T x) { return select(x); }
export template<class T> constexpr T keep(T x) { return x; }
