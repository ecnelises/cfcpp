using Element = int;
template<class T = Element> concept Good = true;
inline int check() { return Good<> ? 21 : 0; }
