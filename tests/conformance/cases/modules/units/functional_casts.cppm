export module functional_casts;
export template <class T, class U> T convert(U x) { return T(x); }
export template <class T, class U> T checked(U x) { return static_cast<T>(x); }
